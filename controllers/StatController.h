#pragma once
#include <QVector>
#include <QMap>
#include <QPair>
#include "../models/Transaction.h"   // CategorieTransaction
#include "../data/DataManager.h"     // IndicateursCles + méthodes stats

// Contrôleur dédié aux statistiques.
// Rôle unique : déléguer les requêtes d'agrégation à DataManager
// et transmettre les résultats aux widgets de la page Statistiques.
// Ne calcule rien, ne stocke rien — respecte strictement le MVC.
class StatController {
public:
    static StatController* getInstance();

    // Solde total du client (tous comptes) à la fin de chacun des N derniers mois.
    // Alimente GraphiqueSolde.
    QVector<double> getSoldesMensuels(int idClient, int mois = 12);

    // Somme des dépenses par catégorie (retrait + virement_sortant uniquement).
    // Alimente CamembertDepenses.
    QMap<CategorieTransaction, double> getRepartitionDepenses(int idClient);

    // Total recettes (first) et total dépenses (second), tous comptes confondus.
    // Alimente HistogrammeRecettesDepenses.
    QPair<double, double> getRecettesDepenses(int idClient);

    // Solde moyen, dépense max, taux d'épargne.
    // Alimente IndicateurSolde.
    IndicateursCles getIndicateurs(int idClient);

private:
    StatController() = default;
};