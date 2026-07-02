#pragma once
#include <QWidget>
#include <QLabel>
#include "widgets/GraphiqueSolde.h"
#include "widgets/CamembertDepenses.h"
#include "widgets/HistogrammeRecettesDepenses.h"
#include "widgets/IndicateurSolde.h"

// Vue assemblant les 4 widgets de statistiques.
// Responsabilités :
//   1. Instancier et positionner les widgets
//   2. Appeler StatController pour charger les données
//   3. Injecter les données dans chaque widget via leurs setters
// Ne contient aucune logique métier — respecte le MVC.
class FenetreStatistiques : public QWidget {
    Q_OBJECT

public:
    explicit FenetreStatistiques(QWidget* parent = nullptr);

    // Appelée par FenetreTableauBord à chaque affichage de la page
    void rafraichir(int idClient);

private:
    GraphiqueSolde*               graphiqueSolde;
    CamembertDepenses*            camembert;
    HistogrammeRecettesDepenses*  histogramme;
    IndicateurSolde*              indicateurs;

    void construireInterface();

    // Génère les labels de mois pour l'axe X du graphique
    // ex: ["Juil 25", "Août 25", ..., "Juin 26"]
    static QVector<QString> genererLabels(int mois);
};