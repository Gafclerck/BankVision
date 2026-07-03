#include "OperationController.h"
#include "../data/DataManager.h"
#include <QDateTime>
#include <cmath>

OperationController* OperationController::getInstance() {
    static OperationController unique;
    return &unique;
}

// ─── Helpers internes ─────────────────────────────────────────────────────────

std::optional<CompteBancaire> OperationController::getCompte(const QString& iban) {
    QVector<CompteBancaire> tous = DataManager::instance().getTousLesComptes();
    for (const CompteBancaire& c : tous)
        if (c.getIBAN() == iban) return c;
    return std::nullopt;
}

bool OperationController::persisterOperation(const QString& iban, const QString& type,
                                              double montant, double soldeApres,
                                              const QString& description,
                                              CategorieTransaction categorie) {
    Transaction t;
    t.id          = 0;
    t.date        = QDateTime::currentDateTime();
    t.type        = type;
    t.montant     = montant;
    t.soldeApres  = soldeApres;
    t.description = description;
    t.categorie   = categorie;  // transmis depuis retirer() ou virer()
    return DataManager::instance().insertTransaction(t, iban)
        && DataManager::instance().updateSolde(iban, soldeApres);
}

// ─── Opérations ───────────────────────────────────────────────────────────────

ResultatOperation OperationController::deposer(const QString& iban, double montant,
                                                const QString& description) {
    if (montant <= 0) return ResultatOperation::MontantInvalide;
    auto opt = getCompte(iban);
    if (!opt) return ResultatOperation::CompteIntrouvable;
    if (opt->getStatut() == StatutCompte::BLOQUE) return ResultatOperation::CompteBloque;

    double nouveauSolde = opt->getSolde() + montant;
    QString desc = description.isEmpty() ? "Dépôt" : description;
    // Pas de categorie : AUTRE par défaut via la struct Transaction
    return persisterOperation(iban, "depot", montant, nouveauSolde, desc)
        ? ResultatOperation::Succes : ResultatOperation::ErreurBase;
}

ResultatOperation OperationController::retirer(const QString& iban, double montant,
                                                const QString& description,
                                                CategorieTransaction categorie) {
    if (montant <= 0) return ResultatOperation::MontantInvalide;
    auto opt = getCompte(iban);
    if (!opt) return ResultatOperation::CompteIntrouvable;
    if (opt->getStatut() == StatutCompte::BLOQUE) return ResultatOperation::CompteBloque;
    if (opt->getSolde() < montant) return ResultatOperation::SoldeInsuffisant;

    double nouveauSolde = opt->getSolde() - montant;
    QString desc = description.isEmpty() ? "Retrait" : description;
    return persisterOperation(iban, "retrait", montant, nouveauSolde, desc, categorie)
        ? ResultatOperation::Succes : ResultatOperation::ErreurBase;
}

ResultatOperation OperationController::virer(const QString& ibanSource,
                                              const QString& ibanDest,
                                              double montant,
                                              const QString& description,
                                              CategorieTransaction categorie) {
    if (montant <= 0) return ResultatOperation::MontantInvalide;
    if (ibanSource == ibanDest) return ResultatOperation::MontantInvalide;

    auto source = getCompte(ibanSource);
    if (!source) return ResultatOperation::CompteIntrouvable;
    if (source->getStatut() == StatutCompte::BLOQUE) return ResultatOperation::CompteBloque;
    if (source->getSolde() < montant) return ResultatOperation::SoldeInsuffisant;

    auto dest = getCompte(ibanDest);
    if (!dest) return ResultatOperation::CompteIntrouvable;

    QString desc = description.isEmpty() ? "Virement" : description;

    // Débit source : catégorie transmise (dépense catégorisable)
    bool ok1 = persisterOperation(ibanSource, "virement_sortant", montant,
                                   source->getSolde() - montant,
                                   desc + " → " + ibanDest.right(6),
                                   categorie);
    // Crédit destination : toujours AUTRE (recette, pas une dépense)
    bool ok2 = persisterOperation(ibanDest, "virement_entrant", montant,
                                   dest->getSolde() + montant,
                                   desc + " ← " + ibanSource.right(6));

    return (ok1 && ok2) ? ResultatOperation::Succes : ResultatOperation::ErreurBase;
}

// ─── Prêt ─────────────────────────────────────────────────────────────────────

SimulationPret OperationController::simulerPret(double montant,
                                                 double tauxAnnuel,
                                                 int dureeMois) {
    SimulationPret sim;
    sim.montant    = montant;
    sim.tauxAnnuel = tauxAnnuel;
    sim.dureesMois = dureeMois;

    double tauxMensuel = tauxAnnuel / 100.0 / 12.0;
    if (tauxMensuel == 0) {
        sim.mensualite = montant / dureeMois;
    } else {
        double facteur = std::pow(1 + tauxMensuel, dureeMois);
        sim.mensualite = montant * (tauxMensuel * facteur) / (facteur - 1);
    }
    sim.coutTotal = sim.mensualite * dureeMois;
    return sim;
}

ResultatOperation OperationController::demanderPret(const QString& iban,
                                                      double montant,
                                                      double tauxAnnuel,
                                                      int dureeMois) {
    if (montant <= 0) return ResultatOperation::MontantInvalide;

    auto opt = getCompte(iban);
    if (!opt) return ResultatOperation::CompteIntrouvable;

    // On n'insère plus dans transactions et on ne crédite plus le compte.
    // On crée une demande en attente que l'admin devra valider ou rejeter.
    DemandePret d;
    d.idClient  = opt->getIdClient();
    d.iban      = iban;
    d.montant   = montant;
    d.taux      = tauxAnnuel;
    d.dureeMois = dureeMois;
    d.date      = QDateTime::currentDateTime();
    // statut "en_attente" est mis par défaut dans insertDemandePret()

    return DataManager::instance().insertDemandePret(d)
        ? ResultatOperation::Succes
        : ResultatOperation::ErreurBase;
}