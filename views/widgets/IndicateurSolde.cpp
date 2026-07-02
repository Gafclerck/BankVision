#include "IndicateurSolde.h"
#include <QVBoxLayout>

IndicateurSolde::IndicateurSolde(QWidget* parent)
    : QWidget(parent)
{
    QHBoxLayout* layout = new QHBoxLayout(this);
    layout->setSpacing(16);
    layout->setContentsMargins(0, 0, 0, 0);

    // Les 3 cartes — creerCarte() injecte le pointeur label par référence
    layout->addWidget(creerCarte("Solde moyen",   labelSoldeMoyenValeur));
    layout->addWidget(creerCarte("Dépense max",   labelDepenseMaxValeur));
    layout->addWidget(creerCarte("Taux d'épargne", labelTauxEpargneValeur));

    setMinimumHeight(100);
}

QWidget* IndicateurSolde::creerCarte(const QString& titre, QLabel*& labelValeur) {
    QWidget* carte = new QWidget(this);
    carte->setObjectName("carteIndicateur");

    QVBoxLayout* layout = new QVBoxLayout(carte);
    layout->setContentsMargins(20, 16, 20, 16);
    layout->setSpacing(8);

    // Titre de l'indicateur — fixe, jamais mis à jour
    QLabel* labelTitre = new QLabel(titre, carte);
    labelTitre->setObjectName("titreindicateur");
    labelTitre->setAlignment(Qt::AlignCenter);
    labelTitre->setStyleSheet("color: #90caf9; font-size: 13px;");
    layout->addWidget(labelTitre);

    // Valeur — mise à jour par setIndicateurs()
    // On injecte le pointeur dans la variable membre via la référence
    labelValeur = new QLabel("—", carte);
    labelValeur->setAlignment(Qt::AlignCenter);
    labelValeur->setStyleSheet(
        "color: #ffffff; font-size: 20px; font-weight: bold;"
    );
    layout->addWidget(labelValeur);

    return carte;
}

void IndicateurSolde::setIndicateurs(const IndicateursCles& indicateurs) {
    // Solde moyen formaté en FCFA
    labelSoldeMoyenValeur->setText(
        QString("%1 FCFA").arg(indicateurs.soldeMoyen, 0, 'f', 0)
    );

    // Dépense max formatée en FCFA
    labelDepenseMaxValeur->setText(
        QString("%1 FCFA").arg(indicateurs.depenseMax, 0, 'f', 0)
    );

    // Taux d'épargne en pourcentage — couleur selon la valeur
    // Vert si positif (on épargne), rouge si négatif (on dépense plus qu'on gagne)
    double taux = indicateurs.tauxEpargne;
    labelTauxEpargneValeur->setText(
        QString("%1 %").arg(taux, 0, 'f', 1)
    );
    labelTauxEpargneValeur->setStyleSheet(
        QString("color: %1; font-size: 20px; font-weight: bold;")
            .arg(taux >= 0 ? "#66bb6a" : "#ef5350")
    );
}