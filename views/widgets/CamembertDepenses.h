#pragma once
#include <QWidget>
#include <QMap>
#include "../../models/Transaction.h"  // CategorieTransaction

// Widget de dessin custom : camembert de répartition des dépenses par catégorie.
// Reçoit un QMap<CategorieTransaction, double> via setDonnees() et se redessine.
// Ne connaît pas StatController — respecte le MVC.
class CamembertDepenses : public QWidget {
    Q_OBJECT

public:
    explicit CamembertDepenses(QWidget* parent = nullptr);
    void setDonnees(const QMap<CategorieTransaction, double>& donnees);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    QMap<CategorieTransaction, double> donnees;

    // Couleur associée à chaque catégorie — cohérente avec le thème sombre
    static QColor couleurCategorie(CategorieTransaction cat);

    // Nom lisible pour la légende
    static QString nomCategorie(CategorieTransaction cat);

    void dessinerFond(QPainter& p);
    void dessinerCamembert(QPainter& p, const QRectF& rect, double total);
    void dessinerLegende(QPainter& p, int xLegende, double total);
    void dessinerMessageVide(QPainter& p, int W, int H);
};