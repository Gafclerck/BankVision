#pragma once
#include <QString>
#include <QDateTime>

// Représente une opération sur un compte (dépôt, retrait, virement...).
// Simple struct de données, sans logique : c'est exactement la définition
// donnée par le cours (page 16), juste déplacée dans son propre fichier
// pour respecter l'arborescence recommandée (page 15).
struct Transaction {
    int id;
    QDateTime date;
    QString type;        // "depot", "retrait", "virement"
    double montant;
    double soldeApres;
    QString description;
};
