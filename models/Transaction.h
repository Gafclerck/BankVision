#pragma once
#include <QString>
#include <QDateTime>

enum class CategorieTransaction {
    ALIMENTATION,
    LOGEMENT,
    TRANSPORT,
    SANTE,
    LOISIRS,
    SALAIRE,
    AUTRE
};

struct Transaction {
    int id = 0;
    QDateTime date;
    QString type;// "depot", "retrait", "virement_sortant", etc.
    double montant  = 0.0;
    double soldeApres= 0.0;
    QString description;
    CategorieTransaction categorie= CategorieTransaction::AUTRE;
};