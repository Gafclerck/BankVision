#pragma once
#include <QString>
#include <QSqlDatabase>
#include <QVector>
#include <optional>
#include "../models/Client.h"
#include "../models/CompteBancaire.h"

class DataManager {
public:
    static DataManager& instance();
    bool initialiser(const QString& cheminFichier);

    // --- Module Authentification ---
    std::optional<Client> getClientByEmail(const QString& email);
    bool insertClient(const Client& client);

    // --- Module Gestion des Comptes ---
    QVector<CompteBancaire> getComptesParClient(int idClient);
    QVector<CompteBancaire> getTousLesComptes();
    bool insertCompte(const CompteBancaire& compte, int idClient);
    bool updateSolde(const QString& iban, double nouveauSolde);

    // --- Module Transactions ---
    bool insertTransaction(const Transaction& t, const QString& iban);
    QVector<Transaction> getTransactions(const QString& iban, int limite = 30);

private:
    DataManager() = default;
    QSqlDatabase db;
    void creerTablesSiNecessaire();

    // Conversions enum ↔ QString pour le stockage SQLite
    static QString typeCompteVersString(TypeCompte type);
    static TypeCompte stringVersTypeCompte(const QString& str);
    static QString statutCompteVersString(StatutCompte statut);
    static StatutCompte stringVersStatutCompte(const QString& str);
};
