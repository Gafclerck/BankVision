#pragma once
#include <QWidget>
#include <QLabel>
#include <QHBoxLayout>
#include "../../data/DataManager.h"  // IndicateursCles

// Widget composé : affiche 3 indicateurs clés sous forme de cartes.
// Contrairement aux autres widgets de statistiques, celui-ci utilise
// des QLabel dans un layout — pas de QPainter — car les indicateurs
// sont de simples valeurs textuelles, pas des graphiques.
class IndicateurSolde : public QWidget {
    Q_OBJECT

public:
    explicit IndicateurSolde(QWidget* parent = nullptr);
    void setIndicateurs(const IndicateursCles& indicateurs);

private:
    // Chaque carte a un label titre (fixe) et un label valeur (mis à jour)
    QLabel* labelSoldeMoyenValeur;
    QLabel* labelDepenseMaxValeur;
    QLabel* labelTauxEpargneValeur;

    // Crée une carte avec un titre et un label valeur injecté par référence
    QWidget* creerCarte(const QString& titre, QLabel*& labelValeur);
};