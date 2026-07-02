#pragma once
#include <QWidget>

class HistogrammeRecettesDepenses : public QWidget {
    Q_OBJECT

public:
    explicit HistogrammeRecettesDepenses(QWidget* parent = nullptr);
    void setDonnees(double recettes, double depenses);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    double recettes = 0.0;
    double depenses = 0.0;

    static constexpr int MARGE_GAUCHE = 70;
    static constexpr int MARGE_DROITE = 20;
    static constexpr int MARGE_HAUT   = 30;
    static constexpr int MARGE_BAS    = 50;  // espace pour labels sous les barres

    void dessinerFond(QPainter& p);
    void dessinerBarres(QPainter& p, int W, int H);
    void dessinerLegende(QPainter& p, int W, int H);
    void dessinerMessageVide(QPainter& p, int W, int H);
};