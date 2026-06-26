#include "DataManager.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QDebug>

// ─── Singleton ────────────────────────────────────────────────────────────────

DataManager& DataManager::instance() {
    static DataManager unique;
    return unique;
}

// ─── Initialisation ───────────────────────────────────────────────────────────

bool DataManager::initialiser(const QString& cheminFichier) {
    // Évite de recréer une connexion si elle existe déjà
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

    // Active les clés étrangères (désactivées par défaut dans SQLite)
    QSqlQuery(db).exec("PRAGMA foreign_keys = ON");

    creerTablesSiNecessaire();
    return true;
}

void DataManager::creerTablesSiNecessaire() {
    QSqlQuery q(db);

    // Table clients — schéma validé avec toi
    q.exec("CREATE TABLE IF NOT EXISTS clients ("
           "id        INTEGER PRIMARY KEY AUTOINCREMENT,"
           "nom       VARCHAR(200),"
           "prenom    VARCHAR(200),"
           "email     VARCHAR(100) UNIQUE NOT NULL,"
           "adresse   TEXT,"
           "telephone VARCHAR(50) UNIQUE,"
           "mdp_hash  TEXT)");

    // Table comptes — liée à clients via id_client
    q.exec("CREATE TABLE IF NOT EXISTS comptes ("
           "id         INTEGER PRIMARY KEY AUTOINCREMENT,"
           "iban       VARCHAR(34) UNIQUE NOT NULL,"
           "type       VARCHAR(20),"       // "courant","epargne","professionnel"
           "solde      REAL DEFAULT 0,"
           "statut     VARCHAR(10) DEFAULT 'actif',"
           "id_client  INTEGER NOT NULL,"
           "FOREIGN KEY (id_client) REFERENCES clients(id))");

    // Table transactions — liée à comptes via iban
    q.exec("CREATE TABLE IF NOT EXISTS transactions ("
           "id          INTEGER PRIMARY KEY AUTOINCREMENT,"
           "iban_compte VARCHAR(34),"
           "date        TEXT,"             // ISO 8601 : "2026-06-23T14:35:00"
           "type        VARCHAR(20),"      // "depot","retrait","virement"
           "montant     REAL,"
           "solde_apres REAL,"
           "description TEXT,"
           "FOREIGN KEY (iban_compte) REFERENCES comptes(iban))");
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

// ─── Module Authentification ──────────────────────────────────────────────────

std::optional<Client> DataManager::getClientByEmail(const QString& email) {
    QSqlQuery q(db);
    q.prepare("SELECT id, nom, prenom, email, adresse, telephone, mdp_hash "
              "FROM clients WHERE email = ?");
    q.addBindValue(email);

    if (!q.exec() || !q.next()) return std::nullopt;

    Client client(
        q.value(1).toString(),  // nom
        q.value(2).toString(),  // prenom
        q.value(3).toString(),  // email
        q.value(4).toString(),  // adresse
        q.value(5).toString(),  // telephone
        q.value(6).toString()   // passwordHash
    );
    client.setId(q.value(0).toInt());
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
            q.value(0).toString(),                      // iban
            stringVersTypeCompte(q.value(1).toString()), // type
            q.value(2).toDouble()                        // solde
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
    q.prepare("INSERT INTO transactions (iban_compte, date, type, montant, solde_apres, description) "
              "VALUES (?, ?, ?, ?, ?, ?)");
    q.addBindValue(iban);
    q.addBindValue(t.date.toString(Qt::ISODate));
    q.addBindValue(t.type);
    q.addBindValue(t.montant);
    q.addBindValue(t.soldeApres);
    q.addBindValue(t.description);
    return q.exec();
}

QVector<Transaction> DataManager::getTransactions(const QString& iban, int limite) {
    QSqlQuery q(db);
    q.prepare("SELECT date, type, montant, solde_apres, description "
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
        transactions.append(t);
    }
    return transactions;
}
