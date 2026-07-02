#include "GraphiqueSolde.h"
#include <QPainter>
#include <QPainterPath>
#include <QLinearGradient>
#include <QFontMetrics>
#include <algorithm>

GraphiqueSolde::GraphiqueSolde(QWidget* parent)
    : QWidget(parent)
{
    // Taille minimale raisonnable pour que la courbe soit lisible
    setMinimumSize(400, 220);
}

void GraphiqueSolde::setValeurs(const QVector<double>& nouvellesValeurs) {
    valeurs = nouvellesValeurs;
    update();  // planifie un redessin — ne jamais appeler paintEvent() directement
}

void GraphiqueSolde::setLabels(const QVector<QString>& nouveauxLabels) {
    labels = nouveauxLabels;
    update();
}

// ─── paintEvent ───────────────────────────────────────────────────────────────
// Qt appelle cette méthode automatiquement à chaque redessin.
// On décompose le dessin en sous-méthodes pour garder paintEvent lisible.

void GraphiqueSolde::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);

    int W = width();
    int H = height();

    dessinerFond(p);

    // Cas "aucune donnée" : message centré, pas de courbe
    if (valeurs.size() < 2) {
        dessinerMessageVide(p, W, H);
        return;
    }

    double maxV = *std::max_element(valeurs.begin(), valeurs.end());
    double minV = *std::min_element(valeurs.begin(), valeurs.end());

    // Si toutes les valeurs sont identiques, on élargit artificiellement
    // la plage pour éviter une division par zéro dans yPt()
    if (maxV == minV) {
        maxV = minV + 1;
    }

    dessinerAxes(p, W, H, minV, maxV);
    dessinerCourbe(p, W, H, minV, maxV);
    dessinerPoints(p, W, H, minV, maxV);
}

// ─── Sous-méthodes de dessin ──────────────────────────────────────────────────

void GraphiqueSolde::dessinerFond(QPainter& p) {
    // Dégradé vertical sombre — conservé du code prof
    QLinearGradient bg(0, 0, 0, height());
    bg.setColorAt(0.0, QColor(18, 36, 74));
    bg.setColorAt(1.0, QColor(10, 20, 40));
    p.fillRect(rect(), bg);
}

void GraphiqueSolde::dessinerAxes(QPainter& p, int W, int H,
                                   double minV, double maxV) {
    // Lambdas de conversion coordonnées → pixels
    // Identiques au code prof, mais avec les nouvelles marges asymétriques
    auto xPt = [&](int i) -> double {
        return MARGE_GAUCHE + (double)i * (W - MARGE_GAUCHE - MARGE_DROITE)
               / (valeurs.size() - 1);
    };
    auto yPt = [&](double v) -> double {
        return MARGE_HAUT + (1.0 - (v - minV) / (maxV - minV))
               * (H - MARGE_HAUT - MARGE_BAS);
    };

    p.setPen(QPen(QColor(60, 80, 120), 1));

    // Axe Y : 4 graduations avec valeurs
    p.setFont(QFont("Arial", 8));
    p.setPen(QColor(150, 170, 200));
    for (int i = 0; i <= 3; ++i) {
        double val  = minV + (maxV - minV) * i / 3.0;
        double yPos = yPt(val);

        // Ligne de grille horizontale en pointillés
        p.setPen(QPen(QColor(40, 60, 100), 1, Qt::DotLine));
        p.drawLine(QPointF(MARGE_GAUCHE, yPos), QPointF(W - MARGE_DROITE, yPos));

        // Valeur formatée à gauche
        p.setPen(QColor(150, 170, 200));
        QString label;
        if (qAbs(val) >= 1000000)
            label = QString::number(val / 1000000.0, 'f', 1) + "M";
        else if (qAbs(val) >= 1000)
            label = QString::number(val / 1000.0, 'f', 0) + "k";
        else
            label = QString::number(val, 'f', 0);

        p.drawText(QRectF(0, yPos - 10, MARGE_GAUCHE - 6, 20),
                   Qt::AlignRight | Qt::AlignVCenter, label);
    }

    // Axe X : labels des mois
    if (!labels.isEmpty()) {
        p.setFont(QFont("Arial", 8));
        p.setPen(QColor(150, 170, 200));
        int pas = qMax(1, labels.size() / 6); // afficher au max ~6 labels
        for (int i = 0; i < valeurs.size(); ++i) {
            if (i % pas != 0 && i != valeurs.size() - 1) continue;
            QString lbl = (i < labels.size()) ? labels[i] : "";
            double  x   = xPt(i);
            p.drawText(QRectF(x - 25, H - MARGE_BAS + 6, 50, 20),
                       Qt::AlignCenter, lbl);
        }
    }
}

void GraphiqueSolde::dessinerCourbe(QPainter& p, int W, int H,
                                     double minV, double maxV) {
    auto xPt = [&](int i) -> double {
        return MARGE_GAUCHE + (double)i * (W - MARGE_GAUCHE - MARGE_DROITE)
               / (valeurs.size() - 1);
    };
    auto yPt = [&](double v) -> double {
        return MARGE_HAUT + (1.0 - (v - minV) / (maxV - minV))
               * (H - MARGE_HAUT - MARGE_BAS);
    };

    // Zone remplie sous la courbe — dégradé du code prof conservé
    QPainterPath aire;
    aire.moveTo(xPt(0), H - MARGE_BAS);
    for (int i = 0; i < valeurs.size(); ++i)
        aire.lineTo(xPt(i), yPt(valeurs[i]));
    aire.lineTo(xPt(valeurs.size() - 1), H - MARGE_BAS);
    aire.closeSubpath();

    QLinearGradient fill(0, MARGE_HAUT, 0, H - MARGE_BAS);
    fill.setColorAt(0.0, QColor(46, 109, 180, 120));
    fill.setColorAt(1.0, QColor(46, 109, 180, 0));
    p.fillPath(aire, fill);

    // Courbe principale
    QPainterPath courbe;
    courbe.moveTo(xPt(0), yPt(valeurs[0]));
    for (int i = 1; i < valeurs.size(); ++i)
        courbe.lineTo(xPt(i), yPt(valeurs[i]));

    p.setPen(QPen(QColor(100, 180, 255), 2.5));
    p.drawPath(courbe);
}

void GraphiqueSolde::dessinerPoints(QPainter& p, int W, int H,
                                     double minV, double maxV) {
    auto xPt = [&](int i) -> double {
        return MARGE_GAUCHE + (double)i * (W - MARGE_GAUCHE - MARGE_DROITE)
               / (valeurs.size() - 1);
    };
    auto yPt = [&](double v) -> double {
        return MARGE_HAUT + (1.0 - (v - minV) / (maxV - minV))
               * (H - MARGE_HAUT - MARGE_BAS);
    };

    // Point surligné : cercle blanc + cercle bleu
    for (int i = 0; i < valeurs.size(); ++i) {
        QPointF pt(xPt(i), yPt(valeurs[i]));

        // Halo blanc extérieur
        p.setBrush(QColor(255, 255, 255, 60));
        p.setPen(Qt::NoPen);
        p.drawEllipse(pt, 6, 6);

        // Point bleu central — du code prof
        p.setBrush(QColor(100, 180, 255));
        p.setPen(QPen(QColor(255, 255, 255), 1));
        p.drawEllipse(pt, 4, 4);
    }
}

void GraphiqueSolde::dessinerMessageVide(QPainter& p, int W, int H) {
    p.setPen(QColor(100, 130, 180));
    p.setFont(QFont("Arial", 12));
    p.drawText(QRect(0, 0, W, H), Qt::AlignCenter,
               "Aucune donnée disponible\nEffectuez des opérations pour voir l'évolution");
}