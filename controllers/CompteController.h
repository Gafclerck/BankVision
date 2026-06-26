#pragma once
#include <QString>
#include <QVector>
#include "../models/CompteBancaire.h"
#include "../models/Client.h"

enum class ResultatCompte {
    Succes,
    TypeDejaExistant,   // le client a déjà un compte de ce type
    LimiteAtteinte,     // max 3 comptes par client
    ErreurBase
};

class CompteController {
public:
    static CompteController* getInstance();

    // Création d'un compte pour le client connecté
    ResultatCompte creerCompte(const Client& client, TypeCompte type);

    // Lecture
    QVector<CompteBancaire> getComptes(int idClient);

private:
    CompteController() = default;
    static QString genererIBAN();
};
