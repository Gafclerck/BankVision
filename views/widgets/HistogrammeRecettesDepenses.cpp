#include "HistogrammeRecettesDepenses.h"
#include <QPainter>
#include <QPainterPath>
#include <QLinearGradient>
#include <algorithm>

HistogrammeRecettesDepenses::HistogrammeRecettesDepenses(QWidget* parent)
    : QWidget(parent)
{
    setMinimumSize(300, 220);
}

void HistogrammeRecettesDepenses::setDonnees(double nouvellesRecettes,
                                              double nouvellesDepenses) {
    recettes = nouvellesRecettes;
    depenses = nouvellesDepenses;
    update();
}

// ─── paintEvent ───────────────────────────────────────────────────────────────

void HistogrammeRecettesDepenses::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);

    int W = width();
    int H = height();

    dessinerFond(p);

    if (recettes <= 0.0 && depenses <= 0.0) {
        dessinerMessageVide(p, W, H);
        return;
    }

    dessinerBarres(p, W, H);
    dessinerLegende(p, W, H);
}

// ─── Sous-méthodes ────────────────────────────────────────────────────────────

void HistogrammeRecettesDepenses::dessinerFond(QPainter& p) {
    QLinearGradient bg(0, 0, 0, height());
    bg.setColorAt(0.0, QColor(18, 36, 74));
    bg.setColorAt(1.0, QColor(10, 20, 40));
    p.fillRect(rect(), bg);
}

void HistogrammeRecettesDepenses::dessinerBarres(QPainter& p, int W, int H) {
    // Hauteur disponible pour les barres
    int hauteurMax = H - MARGE_HAUT - MARGE_BAS;

    // La barre la plus haute occupe 100% de hauteurMax
    double valMax = std::max(recettes, depenses);

    // Hauteur de chaque barre en pixels
    int hauteurRecettes = static_cast<int>((recettes / valMax) * hauteurMax);
    int hauteurDepenses = static_cast<int>((depenses / valMax) * hauteurMax);

    // Largeur et position des barres — centrées dans la zone utile
    int zoneUtile  = W - MARGE_GAUCHE - MARGE_DROITE;
    int largeurBarre = zoneUtile / 5;      // chaque barre = 1/5 de la zone
    int espacement   = largeurBarre / 2;   // espace entre les deux barres

    int xTotal = MARGE_GAUCHE + (zoneUtile - 2 * largeurBarre - espacement) / 2;
    int xRecettes = xTotal;
    int xDepenses = xTotal + largeurBarre + espacement;

    int yBase = H - MARGE_BAS;  // ligne de base des barres

    // ── Lignes de grille horizontales ──
    p.setPen(QPen(QColor(40, 60, 100), 1, Qt::DotLine));
    p.setFont(QFont("Arial", 8));
    p.setPen(QColor(150, 170, 200));

    for (int i = 0; i <= 4; ++i) {
        double val  = valMax * i / 4.0;
        int    yPos = yBase - static_cast<int>((val / valMax) * hauteurMax);

        p.setPen(QPen(QColor(40, 60, 100), 1, Qt::DotLine));
        p.drawLine(MARGE_GAUCHE, yPos, W - MARGE_DROITE, yPos);

        // Label axe Y
        p.setPen(QColor(150, 170, 200));
        p.setFont(QFont("Arial", 8));
        QString label;
        if (val >= 1000000)
            label = QString::number(val / 1000000.0, 'f', 1) + "M";
        else if (val >= 1000)
            label = QString::number(val / 1000.0, 'f', 0) + "k";
        else
            label = QString::number(val, 'f', 0);
        p.drawText(QRect(0, yPos - 10, MARGE_GAUCHE - 6, 20),
                   Qt::AlignRight | Qt::AlignVCenter, label);
    }

    // ── Barre Recettes (verte) avec dégradé ──
    QLinearGradient gradRecettes(xRecettes, yBase - hauteurRecettes,
                                  xRecettes, yBase);
    gradRecettes.setColorAt(0.0, QColor(102, 187, 106));   // vert clair en haut
    gradRecettes.setColorAt(1.0, QColor(46, 125, 50));     // vert foncé en bas
    p.setBrush(gradRecettes);
    p.setPen(Qt::NoPen);
    p.drawRoundedRect(xRecettes, yBase - hauteurRecettes,
                      largeurBarre, hauteurRecettes, 4, 4);

    // ── Barre Dépenses (rouge) avec dégradé ──
    QLinearGradient gradDepenses(xDepenses, yBase - hauteurDepenses,
                                  xDepenses, yBase);
    gradDepenses.setColorAt(0.0, QColor(239, 83, 80));     // rouge clair en haut
    gradDepenses.setColorAt(1.0, QColor(183, 28, 28));     // rouge foncé en bas
    p.setBrush(gradDepenses);
    p.setPen(Qt::NoPen);
    p.drawRoundedRect(xDepenses, yBase - hauteurDepenses,
                      largeurBarre, hauteurDepenses, 4, 4);

    // ── Valeurs affichées au-dessus de chaque barre ──
    p.setPen(QColor(200, 220, 255));
    p.setFont(QFont("Arial", 9, QFont::Bold));

    auto formaterMontant = [](double v) -> QString {
        if (v >= 1000000) return QString::number(v / 1000000.0, 'f', 1) + "M";
        if (v >= 1000)    return QString::number(v / 1000.0, 'f', 0) + "k";
        return QString::number(v, 'f', 0);
    };

    p.drawText(QRect(xRecettes, yBase - hauteurRecettes - 22, largeurBarre, 20),
               Qt::AlignCenter, formaterMontant(recettes));
    p.drawText(QRect(xDepenses, yBase - hauteurDepenses - 22, largeurBarre, 20),
               Qt::AlignCenter, formaterMontant(depenses));
}

void HistogrammeRecettesDepenses::dessinerLegende(QPainter& p, int W, int H) {
    int yLegende = H - MARGE_BAS + 10;
    int zoneUtile  = W - MARGE_GAUCHE - MARGE_DROITE;
    int largeurBarre = zoneUtile / 5;
    int espacement   = largeurBarre / 2;
    int xTotal = MARGE_GAUCHE + (zoneUtile - 2 * largeurBarre - espacement) / 2;

    p.setFont(QFont("Arial", 9));

    // Label "Recettes" centré sous la barre verte
    p.setPen(QColor(102, 187, 106));
    p.drawText(QRect(xTotal, yLegende, largeurBarre, 20),
               Qt::AlignCenter, "Recettes");

    // Label "Dépenses" centré sous la barre rouge
    p.setPen(QColor(239, 83, 80));
    p.drawText(QRect(xTotal + largeurBarre + espacement, yLegende, largeurBarre, 20),
               Qt::AlignCenter, "Dépenses");
}

void HistogrammeRecettesDepenses::dessinerMessageVide(QPainter& p, int W, int H) {
    p.setPen(QColor(100, 130, 180));
    p.setFont(QFont("Arial", 12));
    p.drawText(QRect(0, 0, W, H), Qt::AlignCenter,
               "Aucune donnée disponible\nEffectuez des opérations pour voir la comparaison");
}