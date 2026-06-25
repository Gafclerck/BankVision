#include "CompteBancaire.h"
#include <algorithm>

CompteBancaire::CompteBancaire(const QString& iban, TypeCompte type, double soldeInitial)
    : iban(iban), solde(soldeInitial), type(type), statut(StatutCompte::ACTIF)
{
}

bool CompteBancaire::deposer(double montant, const QString& desc) {
    if (montant <= 0) return false;
    solde += montant;
    enregistrerTransaction("depot", montant, desc);
    return true;
}

bool CompteBancaire::retirer(double montant, const QString& desc) {
    if (montant <= 0) return false;
    if (montant > solde) return false;  // solde insuffisant : on refuse
    solde -= montant;
    enregistrerTransaction("retrait", montant, desc);
    return true;
}

bool CompteBancaire::virer(CompteBancaire& dest, double montant) {
    if (montant <= 0) return false;
    if (!retirer(montant, "Virement vers " + dest.getIBAN())) return false;
    dest.deposer(montant, "Virement depuis " + iban);
    return true;
}

QVector<Transaction> CompteBancaire::getHistorique(int n) const {
    int debut = historique.size() > n ? (int)(historique.size() - n) : 0;
    return historique.mid(debut);
}

double CompteBancaire::getSoldeMoyen(int jours) const {
    Q_UNUSED(jours);  // sera affiné à l'étape Statistiques avec de vraies dates
    if (historique.isEmpty()) return solde;
    double total = 0;
    for (const auto& t : historique) total += t.soldeApres;
    return total / historique.size();
}

QVector<double> CompteBancaire::getSoldesMensuels(int mois) const {
    // Version simplifiée pour l'instant : renvoie le solde actuel répété.
    // Sera remplacée par un vrai calcul mensuel quand on construira le
    // module Statistiques (on aura alors besoin de dates précises par mois).
    QVector<double> resultat;
    for (int i = 0; i < mois; ++i) resultat.append(solde);
    return resultat;
}

void CompteBancaire::enregistrerTransaction(const QString& t, double m, const QString& d) {
    Transaction tr;
    tr.id = historique.size() + 1; // a changer
    tr.date = QDateTime::currentDateTime();
    tr.type = t;
    tr.montant = m;
    tr.soldeApres = solde;
    tr.description = d;
    historique.append(tr);
}
