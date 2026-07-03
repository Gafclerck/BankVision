#pragma once
#include <QString>
#include <QVector>
#include "CompteBancaire.h"

class Client {
public:
    Client(const QString& nom, const QString& prenom, const QString& email,
           const QString& adresse, const QString& telephone, const QString& passwordHash);

    // Accesseurs
    int     getId() const { return id; }
    QString getNom() const { return nom; }
    QString getPrenom() const { return prenom; }
    QString getEmail() const { return email; }
    QString getAdresse() const { return adresse; }
    QString getTelephone() const { return telephone; }
    bool getIsAdmin() const { return isAdmin; }
    QString getPasswordHash()   const { return passwordHash; }

    // Mutateurs
    void setId(int newId) { id = newId; }
    void setIsAdmin(bool val) { isAdmin = val; }

    // Gestion des comptes possédés en mémoire
    void ajouterCompte(const CompteBancaire& compte);
    QVector<CompteBancaire>&       getComptes();
    const QVector<CompteBancaire>& getComptes() const;

private:
    int     id = -1;
    QString nom;
    QString prenom;
    QString email;
    QString adresse;
    QString telephone;
    QString passwordHash;
    bool isAdmin = false;
    QVector<CompteBancaire> comptes;
};
