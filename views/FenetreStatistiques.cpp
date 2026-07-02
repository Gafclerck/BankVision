#include "FenetreStatistiques.h"
#include "../controllers/StatController.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QDate>

FenetreStatistiques::FenetreStatistiques(QWidget* parent)
    : QWidget(parent)
{
    construireInterface();
}

void FenetreStatistiques::construireInterface() {
    QVBoxLayout* layoutPrincipal = new QVBoxLayout(this);
    layoutPrincipal->setContentsMargins(30, 30, 30, 20);
    layoutPrincipal->setSpacing(16);

    // Titre de la page
    QLabel* titre = new QLabel("Statistiques & Tableau de Bord", this);
    titre->setObjectName("titrePage");
    layoutPrincipal->addWidget(titre);

    // ── Ligne 1 : courbe + camembert ──
    QHBoxLayout* ligne1 = new QHBoxLayout();
    ligne1->setSpacing(16);

    graphiqueSolde = new GraphiqueSolde(this);
    camembert      = new CamembertDepenses(this);

    ligne1->addWidget(graphiqueSolde, 1);  // ratio 1:1
    ligne1->addWidget(camembert, 1);
    layoutPrincipal->addLayout(ligne1, 2); // prend 2 parts de hauteur

    // ── Ligne 2 : indicateurs clés (pleine largeur) ──
    indicateurs = new IndicateurSolde(this);
    layoutPrincipal->addWidget(indicateurs, 0); // hauteur naturelle

    // ── Ligne 3 : histogramme à gauche, espace à droite ──
    QHBoxLayout* ligne3 = new QHBoxLayout();
    ligne3->setSpacing(16);

    histogramme = new HistogrammeRecettesDepenses(this);
    ligne3->addWidget(histogramme, 1);
    ligne3->addStretch(1);  // espace vide symétrique à droite
    layoutPrincipal->addLayout(ligne3, 1); // prend 1 part de hauteur
}

void FenetreStatistiques::rafraichir(int idClient) {
    StatController* stat = StatController::getInstance();

    // ── GraphiqueSolde ──
    QVector<double>  soldes = stat->getSoldesMensuels(idClient, 12);
    QVector<QString> labels = genererLabels(12);
    graphiqueSolde->setValeurs(soldes);
    graphiqueSolde->setLabels(labels);

    // ── CamembertDepenses ──
    camembert->setDonnees(stat->getRepartitionDepenses(idClient));

    // ── HistogrammeRecettesDepenses ──
    auto [recettes, depenses] = stat->getRecettesDepenses(idClient);
    histogramme->setDonnees(recettes, depenses);

    // ── IndicateurSolde ──
    indicateurs->setIndicateurs(stat->getIndicateurs(idClient));
}

QVector<QString> FenetreStatistiques::genererLabels(int mois) {
    // Noms de mois abrégés en français
    static const QStringList MOIS_FR = {
        "Jan", "Fév", "Mar", "Avr", "Mai", "Juin",
        "Juil", "Août", "Sep", "Oct", "Nov", "Déc"
    };

    QVector<QString> labels;
    QDate aujourd_hui = QDate::currentDate();

    for (int i = mois - 1; i >= 0; --i) {
        QDate d = aujourd_hui.addMonths(-i);
        // Format : "Jan 26", "Fév 26"... — année sur 2 chiffres pour la lisibilité
        labels.append(MOIS_FR[d.month() - 1] + " " +
                      QString::number(d.year()).right(2));
    }
    return labels;
}