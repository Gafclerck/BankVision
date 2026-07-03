#include "DataManager.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QDate>
#include <QDebug>

// ─── Singleton ────────────────────────────────────────────────────────────────

DataManager& DataManager::instance() {
    static DataManager unique;
    return unique;
}

// ─── Initialisation ───────────────────────────────────────────────────────────

bool DataManager::initialiser(const QString& cheminFichier) {
    if (QSqlDatabase::contains("bankvision")) {
        db = QSqlDatabase::database("bankvision");
        return db.isOpen();
    }
    db = QSqlDatabase::addDatabase("QSQLITE", "bankvision");
    db.setDatabaseName(cheminFichier);
    if (!db.open()) {
        qCritical() << "Échec ouverture base :" << db.lastError().text();
        return false;
    }
    QSqlQuery(db).exec("PRAGMA foreign_keys = ON");
    creerTablesSiNecessaire();
    return true;
}

void DataManager::creerTablesSiNecessaire() {
    QSqlQuery q(db);

    q.exec("CREATE TABLE IF NOT EXISTS clients ("
           "id        INTEGER PRIMARY KEY AUTOINCREMENT,"
           "nom       VARCHAR(200),"
           "prenom    VARCHAR(200),"
           "email     VARCHAR(100) UNIQUE NOT NULL,"
           "adresse   TEXT,"
           "telephone VARCHAR(50) UNIQUE,"
           "mdp_hash  TEXT)");

    q.exec("CREATE TABLE IF NOT EXISTS comptes ("
           "id         INTEGER PRIMARY KEY AUTOINCREMENT,"
           "iban       VARCHAR(34) UNIQUE NOT NULL,"
           "type       VARCHAR(20),"
           "solde      REAL DEFAULT 0,"
           "statut     VARCHAR(10) DEFAULT 'actif',"
           "id_client  INTEGER NOT NULL,"
           "FOREIGN KEY (id_client) REFERENCES clients(id))");

    q.exec("CREATE TABLE IF NOT EXISTS transactions ("
           "id          INTEGER PRIMARY KEY AUTOINCREMENT,"
           "iban_compte VARCHAR(34),"
           "date        TEXT,"
           "type        VARCHAR(20),"
           "montant     REAL,"
           "solde_apres REAL,"
           "description TEXT,"
           "FOREIGN KEY (iban_compte) REFERENCES comptes(iban))");

    // executer au premier lancement mais bug silencieux apres
    QSqlQuery(db).exec(
        "ALTER TABLE transactions ADD COLUMN categorie VARCHAR(20) DEFAULT 'autre'"
    );

    // Migration : ajoute is_admin sur clients si absent
// Même pattern que la migration categorie — erreur silencieuse ignorée au 2ème lancement
QSqlQuery(db).exec(
    "ALTER TABLE clients ADD COLUMN is_admin INTEGER DEFAULT 0"
);

// Nouvelle table : demandes de prêt en attente de validation admin
// Séparée de transactions : une demande a un cycle de vie propre
// (en_attente → approuve/rejete) distinct des faits comptables définitifs
q.exec("CREATE TABLE IF NOT EXISTS demandes_pret ("
       "id         INTEGER PRIMARY KEY AUTOINCREMENT,"
       "id_client  INTEGER NOT NULL,"
       "iban       VARCHAR(34) NOT NULL,"
       "montant    REAL,"
       "taux       REAL,"
       "duree_mois INTEGER,"
       "statut     VARCHAR(15) DEFAULT 'en_attente',"
       "date       TEXT,"
       "FOREIGN KEY (id_client) REFERENCES clients(id),"
       "FOREIGN KEY (iban) REFERENCES comptes(iban))"
    );
}

// ─── Conversions enum ↔ QString ───────────────────────────────────────────────

QString DataManager::typeCompteVersString(TypeCompte type) {
    switch (type) {
        case TypeCompte::COURANT:       return "courant";
        case TypeCompte::EPARGNE:       return "epargne";
        case TypeCompte::PROFESSIONNEL: return "professionnel";
    }
    return "courant";
}

TypeCompte DataManager::stringVersTypeCompte(const QString& str) {
    if (str == "epargne")       return TypeCompte::EPARGNE;
    if (str == "professionnel") return TypeCompte::PROFESSIONNEL;
    return TypeCompte::COURANT;
}

QString DataManager::statutCompteVersString(StatutCompte statut) {
    switch (statut) {
        case StatutCompte::ACTIF:  return "actif";
        case StatutCompte::BLOQUE: return "bloque";
        case StatutCompte::FERME:  return "ferme";
    }
    return "actif";
}

StatutCompte DataManager::stringVersStatutCompte(const QString& str) {
    if (str == "bloque") return StatutCompte::BLOQUE;
    if (str == "ferme")  return StatutCompte::FERME;
    return StatutCompte::ACTIF;
}

QString DataManager::categorieVersString(CategorieTransaction cat) {
    switch (cat) {
        case CategorieTransaction::ALIMENTATION: return "alimentation";
        case CategorieTransaction::LOGEMENT:     return "logement";
        case CategorieTransaction::TRANSPORT:    return "transport";
        case CategorieTransaction::SANTE:        return "sante";
        case CategorieTransaction::LOISIRS:      return "loisirs";
        case CategorieTransaction::SALAIRE:      return "salaire";
        case CategorieTransaction::AUTRE:        return "autre";
    }
    return "autre";
}

CategorieTransaction DataManager::stringVersCategorie(const QString& str) {
    if (str == "alimentation") return CategorieTransaction::ALIMENTATION;
    if (str == "logement")     return CategorieTransaction::LOGEMENT;
    if (str == "transport")    return CategorieTransaction::TRANSPORT;
    if (str == "sante")        return CategorieTransaction::SANTE;
    if (str == "loisirs")      return CategorieTransaction::LOISIRS;
    if (str == "salaire")      return CategorieTransaction::SALAIRE;
    return CategorieTransaction::AUTRE;
}

// ─── Module Authentification ──────────────────────────────────────────────────

std::optional<Client> DataManager::getClientByEmail(const QString& email) {
    QSqlQuery q(db);
    q.prepare("SELECT id, nom, prenom, email, adresse, telephone, mdp_hash, is_admin "
              "FROM clients WHERE email = ?");
    q.addBindValue(email);
    if (!q.exec() || !q.next()) return std::nullopt;

    Client client(
        q.value(1).toString(), q.value(2).toString(), q.value(3).toString(),
        q.value(4).toString(), q.value(5).toString(), q.value(6).toString()
    );
    client.setId(q.value(0).toInt());
    client.setIsAdmin(q.value(7).toBool());
    return client;
}

bool DataManager::insertClient(const Client& client) {
    QSqlQuery q(db);
    q.prepare("INSERT INTO clients (nom, prenom, email, adresse, telephone, mdp_hash) "
              "VALUES (?, ?, ?, ?, ?, ?)");
    q.addBindValue(client.getNom());
    q.addBindValue(client.getPrenom());
    q.addBindValue(client.getEmail());
    q.addBindValue(client.getAdresse());
    q.addBindValue(client.getTelephone());
    q.addBindValue(client.getPasswordHash());
    if (!q.exec()) {
        qWarning() << "insertClient échoué :" << q.lastError().text();
        return false;
    }
    return true;
}

// ─── Module Gestion des Comptes ───────────────────────────────────────────────

QVector<CompteBancaire> DataManager::getTousLesComptes() {
    QSqlQuery q(db);
    q.prepare("SELECT iban, type, solde, statut, id_client FROM comptes");
    QVector<CompteBancaire> comptes;
    if (!q.exec()) {
        qWarning() << "getTousLesComptes échoué :" << q.lastError().text();
        return comptes;
    }
    while (q.next()) {
        CompteBancaire compte(
            q.value(0).toString(),
            stringVersTypeCompte(q.value(1).toString()),
            q.value(2).toDouble()
        );
        compte.setIdClient(q.value(4).toInt());
        comptes.append(compte);
    }
    return comptes;
}

QVector<CompteBancaire> DataManager::getComptesParClient(int idClient) {
    QSqlQuery q(db);
    q.prepare("SELECT iban, type, solde, statut FROM comptes WHERE id_client = ?");
    q.addBindValue(idClient);
    QVector<CompteBancaire> comptes;
    if (!q.exec()) {
        qWarning() << "getComptesParClient échoué :" << q.lastError().text();
        return comptes;
    }
    while (q.next()) {
        CompteBancaire compte(
            q.value(0).toString(),
            stringVersTypeCompte(q.value(1).toString()),
            q.value(2).toDouble()
        );
        compte.setIdClient(idClient);
        comptes.append(compte);
    }
    return comptes;
}

bool DataManager::insertCompte(const CompteBancaire& compte, int idClient) {
    QSqlQuery q(db);
    q.prepare("INSERT INTO comptes (iban, type, solde, statut, id_client) "
              "VALUES (?, ?, ?, ?, ?)");
    q.addBindValue(compte.getIBAN());
    q.addBindValue(typeCompteVersString(compte.getType()));
    q.addBindValue(compte.getSolde());
    q.addBindValue(statutCompteVersString(compte.getStatut()));
    q.addBindValue(idClient);
    if (!q.exec()) {
        qWarning() << "insertCompte échoué :" << q.lastError().text();
        return false;
    }
    return true;
}

bool DataManager::updateSolde(const QString& iban, double nouveauSolde) {
    QSqlQuery q(db);
    q.prepare("UPDATE comptes SET solde = ? WHERE iban = ?");
    q.addBindValue(nouveauSolde);
    q.addBindValue(iban);
    return q.exec();
}

// ─── Module Transactions ──────────────────────────────────────────────────────

bool DataManager::insertTransaction(const Transaction& t, const QString& iban) {
    QSqlQuery q(db);
    // categorie est maintenant inclus dans l'INSERT
    q.prepare("INSERT INTO transactions "
              "(iban_compte, date, type, montant, solde_apres, description, categorie) "
              "VALUES (?, ?, ?, ?, ?, ?, ?)");
    q.addBindValue(iban);
    q.addBindValue(t.date.toString(Qt::ISODate));
    q.addBindValue(t.type);
    q.addBindValue(t.montant);
    q.addBindValue(t.soldeApres);
    q.addBindValue(t.description);
    q.addBindValue(categorieVersString(t.categorie));
    return q.exec();
}

QVector<Transaction> DataManager::getTransactions(const QString& iban, int limite) {
    QSqlQuery q(db);
    // Ajout de categorie en colonne 5 (index 5)
    q.prepare("SELECT date, type, montant, solde_apres, description, categorie "
              "FROM transactions WHERE iban_compte = ? "
              "ORDER BY date DESC LIMIT ?");
    q.addBindValue(iban);
    q.addBindValue(limite);

    QVector<Transaction> transactions;
    if (!q.exec()) return transactions;

    int id = 1;
    while (q.next()) {
        Transaction t;
        t.id          = id++;
        t.date        = QDateTime::fromString(q.value(0).toString(), Qt::ISODate);
        t.type        = q.value(1).toString();
        t.montant     = q.value(2).toDouble();
        t.soldeApres  = q.value(3).toDouble();
        t.description = q.value(4).toString();
        t.categorie   = stringVersCategorie(q.value(5).toString());
        transactions.append(t);
    }
    return transactions;
}

// ─── Module Statistiques ──────────────────────────────────────────────────────

QVector<double> DataManager::getSoldesMensuels(int idClient, int mois) {
    // Pour chaque compte du client, on prend la dernière transaction de chaque mois
    // (celle qui reflète le solde en fin de mois).
    // On joint la table sur elle-même pour isoler la ligne à la date MAX par mois/compte.
    QSqlQuery q(db);
    q.prepare(
        "SELECT t.iban_compte, strftime('%Y-%m', t.date) AS mois, t.solde_apres "
        "FROM transactions t "
        "INNER JOIN ("
        "  SELECT iban_compte, strftime('%Y-%m', date) AS mois, MAX(date) AS max_date "
        "  FROM transactions "
        "  WHERE iban_compte IN (SELECT iban FROM comptes WHERE id_client = ?) "
        "  GROUP BY iban_compte, strftime('%Y-%m', date)"
        ") derniere ON t.iban_compte = derniere.iban_compte "
        "          AND t.date = derniere.max_date "
        "ORDER BY mois ASC"
    );
    q.addBindValue(idClient);

    // Map : mois (YYYY-MM) → (iban → solde de fin de mois)
    QMap<QString, QMap<QString, double>> soldesParMoisParCompte;
    if (q.exec()) {
        while (q.next()) {
            QString iban    = q.value(0).toString();
            QString moisStr = q.value(1).toString();
            double  solde   = q.value(2).toDouble();
            soldesParMoisParCompte[moisStr][iban] = solde;
        }
    }

    // Construire la liste des N derniers mois au format "YYYY-MM"
    QVector<QString> moisRecents;
    QDate aujourd_hui = QDate::currentDate();
    for (int i = mois - 1; i >= 0; --i)
        moisRecents.append(aujourd_hui.addMonths(-i).toString("yyyy-MM"));

    // Parcourir chaque mois dans l'ordre chronologique.
    // On propage le dernier solde connu par compte pour les mois sans transaction
    // (si le compte n'a eu aucune opération ce mois-là, son solde n'a pas changé).
    QMap<QString, double> dernierSoldeConnu;  // iban → dernier solde connu
    QVector<double> resultat;

    for (const QString& m : moisRecents) {
        if (soldesParMoisParCompte.contains(m)) {
            // Mettre à jour avec les soldes réels de ce mois
            const auto& soldesCeMois = soldesParMoisParCompte[m];
            for (auto it = soldesCeMois.begin(); it != soldesCeMois.end(); ++it)
                dernierSoldeConnu[it.key()] = it.value();
        }
        // Sommer tous les derniers soldes connus → solde total du client ce mois
        double total = 0.0;
        for (double s : dernierSoldeConnu) total += s;
        resultat.append(total);
    }

    return resultat;
}

QMap<CategorieTransaction, double> DataManager::getRepartitionDepenses(int idClient) {
    QSqlQuery q(db);
    // Filtre sur type dépense uniquement — SALAIRE n'apparaîtra donc jamais ici
    q.prepare(
        "SELECT categorie, SUM(montant) "
        "FROM transactions "
        "WHERE iban_compte IN (SELECT iban FROM comptes WHERE id_client = ?) "
        "AND type IN ('retrait', 'virement_sortant') "
        "GROUP BY categorie"
    );
    q.addBindValue(idClient);

    QMap<CategorieTransaction, double> resultat;
    if (q.exec()) {
        while (q.next()) {
            CategorieTransaction cat = stringVersCategorie(q.value(0).toString());
            resultat[cat] += q.value(1).toDouble();
        }
    }
    return resultat;
}

QPair<double, double> DataManager::getRecettesDepenses(int idClient) {
    QSqlQuery q(db);
    // CASE WHEN inline : une seule passe sur la table pour les deux valeurs
    q.prepare(
        "SELECT "
        "  SUM(CASE WHEN type IN ('depot','virement_entrant','pret') "
        "      THEN montant ELSE 0 END), "
        "  SUM(CASE WHEN type IN ('retrait','virement_sortant') "
        "      THEN montant ELSE 0 END) "
        "FROM transactions "
        "WHERE iban_compte IN (SELECT iban FROM comptes WHERE id_client = ?)"
    );
    q.addBindValue(idClient);

    if (q.exec() && q.next())
        return { q.value(0).toDouble(), q.value(1).toDouble() };
    return { 0.0, 0.0 };
}

IndicateursCles DataManager::getIndicateurs(int idClient) {
    IndicateursCles indicateurs;

    // Solde moyen et dépense max en une seule requête
    QSqlQuery q(db);
    q.prepare(
        "SELECT AVG(solde_apres), "
        "       MAX(CASE WHEN type IN ('retrait','virement_sortant') "
        "           THEN montant ELSE 0 END) "
        "FROM transactions "
        "WHERE iban_compte IN (SELECT iban FROM comptes WHERE id_client = ?)"
    );
    q.addBindValue(idClient);

    if (q.exec() && q.next()) {
        indicateurs.soldeMoyen = q.value(0).toDouble();
        indicateurs.depenseMax = q.value(1).toDouble();
    }

    // Taux d'épargne : réutilise getRecettesDepenses pour ne pas dupliquer la logique
    auto [recettes, depenses] = getRecettesDepenses(idClient);
    if (recettes > 0.0)
        indicateurs.tauxEpargne = (recettes - depenses) / recettes * 100.0;

    return indicateurs;
}


// ─── Module Administration ────────────────────────────────────────────────────

QVector<Client> DataManager::getTousLesClients() {
    QSqlQuery q(db);
    q.prepare("SELECT id, nom, prenom, email, adresse, telephone, mdp_hash, is_admin "
              "FROM clients ORDER BY nom ASC");

    QVector<Client> clients;
    if (!q.exec()) {
        qWarning() << "getTousLesClients échoué :" << q.lastError().text();
        return clients;
    }
    while (q.next()) {
        Client c(
            q.value(1).toString(), q.value(2).toString(), q.value(3).toString(),
            q.value(4).toString(), q.value(5).toString(), q.value(6).toString()
        );
        c.setId(q.value(0).toInt());
        c.setIsAdmin(q.value(7).toBool());
        clients.append(c);
    }
    return clients;
}

bool DataManager::insertDemandePret(const DemandePret& d) {
    QSqlQuery q(db);
    q.prepare("INSERT INTO demandes_pret "
              "(id_client, iban, montant, taux, duree_mois, statut, date) "
              "VALUES (?, ?, ?, ?, ?, 'en_attente', ?)");
    q.addBindValue(d.idClient);
    q.addBindValue(d.iban);
    q.addBindValue(d.montant);
    q.addBindValue(d.taux);
    q.addBindValue(d.dureeMois);
    q.addBindValue(d.date.toString(Qt::ISODate));
    if (!q.exec()) {
        qWarning() << "insertDemandePret échoué :" << q.lastError().text();
        return false;
    }
    return true;
}

QVector<DemandePret> DataManager::getDemandesPretEnAttente() {
    QSqlQuery q(db);
    q.prepare("SELECT id, id_client, iban, montant, taux, duree_mois, statut, date "
              "FROM demandes_pret WHERE statut = 'en_attente' ORDER BY date ASC");

    QVector<DemandePret> demandes;
    if (!q.exec()) {
        qWarning() << "getDemandesPretEnAttente échoué :" << q.lastError().text();
        return demandes;
    }
    while (q.next()) {
        DemandePret d;
        d.id        = q.value(0).toInt();
        d.idClient  = q.value(1).toInt();
        d.iban      = q.value(2).toString();
        d.montant   = q.value(3).toDouble();
        d.taux      = q.value(4).toDouble();
        d.dureeMois = q.value(5).toInt();
        d.statut    = q.value(6).toString();
        d.date      = QDateTime::fromString(q.value(7).toString(), Qt::ISODate);
        demandes.append(d);
    }
    return demandes;
}

bool DataManager::validerDemandePret(int id) {
    // Étape 1 : récupérer les infos de la demande
    QSqlQuery qSelect(db);
    qSelect.prepare("SELECT iban, montant FROM demandes_pret WHERE id = ?");
    qSelect.addBindValue(id);
    if (!qSelect.exec() || !qSelect.next()) {
        qWarning() << "validerDemandePret : demande introuvable id=" << id;
        return false;
    }
    QString iban    = qSelect.value(0).toString();
    double  montant = qSelect.value(1).toDouble();

    // Étape 2 : récupérer le solde actuel du compte
    QSqlQuery qSolde(db);
    qSolde.prepare("SELECT solde FROM comptes WHERE iban = ?");
    qSolde.addBindValue(iban);
    if (!qSolde.exec() || !qSolde.next()) {
        qWarning() << "validerDemandePret : compte introuvable iban=" << iban;
        return false;
    }
    double soldeActuel  = qSolde.value(0).toDouble();
    double nouveauSolde = soldeActuel + montant;

    // Étape 3 : créditer le compte
    QSqlQuery qUpdate(db);
    qUpdate.prepare("UPDATE comptes SET solde = ? WHERE iban = ?");
    qUpdate.addBindValue(nouveauSolde);
    qUpdate.addBindValue(iban);
    if (!qUpdate.exec()) {
        qWarning() << "validerDemandePret : crédit échoué :" << qUpdate.lastError().text();
        return false;
    }

    // Étape 4 : insérer la transaction dans l'historique
    Transaction t;
    t.date        = QDateTime::currentDateTime();
    t.type        = "pret";
    t.montant     = montant;
    t.soldeApres  = nouveauSolde;
    t.description = "Prêt approuvé par l'administration";
    t.categorie   = CategorieTransaction::AUTRE;
    if (!insertTransaction(t, iban)) return false;

    // Étape 5 : marquer la demande comme approuvée
    QSqlQuery qStatut(db);
    qStatut.prepare("UPDATE demandes_pret SET statut = 'approuve' WHERE id = ?");
    qStatut.addBindValue(id);
    return qStatut.exec();
}

bool DataManager::rejeterDemandePret(int id) {
    // Aucun crédit — on change uniquement le statut
    QSqlQuery q(db);
    q.prepare("UPDATE demandes_pret SET statut = 'rejete' WHERE id = ?");
    q.addBindValue(id);
    if (!q.exec()) {
        qWarning() << "rejeterDemandePret échoué :" << q.lastError().text();
        return false;
    }
    return true;
}

QPair<double, double> DataManager::getRecettesDepensesMois(int idClient,
                                                            int mois,
                                                            int annee) {
    // Construire le préfixe "YYYY-MM" pour filtrer avec strftime
    QString prefixe = QString("%1-%2")
                      .arg(annee)
                      .arg(mois, 2, 10, QChar('0')); // "2026-01", "2026-12" etc.

    QSqlQuery q(db);
    q.prepare(
        "SELECT "
        "  SUM(CASE WHEN type IN ('depot','virement_entrant','pret') "
        "      THEN montant ELSE 0 END), "
        "  SUM(CASE WHEN type IN ('retrait','virement_sortant') "
        "      THEN montant ELSE 0 END) "
        "FROM transactions "
        "WHERE iban_compte IN (SELECT iban FROM comptes WHERE id_client = ?) "
        "AND strftime('%Y-%m', date) = ?"
    );
    q.addBindValue(idClient);
    q.addBindValue(prefixe);

    if (q.exec() && q.next())
        return { q.value(0).toDouble(), q.value(1).toDouble() };
    return { 0.0, 0.0 };
}

IndicateursCles DataManager::getIndicateursMois(int idClient, int mois, int annee) {
    IndicateursCles indicateurs;

    QString prefixe = QString("%1-%2")
                      .arg(annee)
                      .arg(mois, 2, 10, QChar('0'));

    // Solde moyen et dépense max sur ce mois uniquement
    QSqlQuery q(db);
    q.prepare(
        "SELECT AVG(solde_apres), "
        "       MAX(CASE WHEN type IN ('retrait','virement_sortant') "
        "           THEN montant ELSE 0 END) "
        "FROM transactions "
        "WHERE iban_compte IN (SELECT iban FROM comptes WHERE id_client = ?) "
        "AND strftime('%Y-%m', date) = ?"
    );
    q.addBindValue(idClient);
    q.addBindValue(prefixe);

    if (q.exec() && q.next()) {
        indicateurs.soldeMoyen = q.value(0).toDouble();
        indicateurs.depenseMax = q.value(1).toDouble();
    }

    // Taux d'épargne calculé sur ce mois
    auto [recettes, depenses] = getRecettesDepensesMois(idClient, mois, annee);
    if (recettes > 0.0)
        indicateurs.tauxEpargne = (recettes - depenses) / recettes * 100.0;

    return indicateurs;
}