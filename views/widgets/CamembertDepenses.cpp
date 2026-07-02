#include "CamembertDepenses.h"
#include <QPainter>
#include <QPainterPath>
#include <QLinearGradient>
#include <cmath>

CamembertDepenses::CamembertDepenses(QWidget* parent)
    : QWidget(parent)
{
    setMinimumSize(380, 220);
}

void CamembertDepenses::setDonnees(const QMap<CategorieTransaction, double>& nouvellesDonnees) {
    donnees = nouvellesDonnees;
    update();  // planifie le redessin — jamais appeler paintEvent() directement
}

// ─── Couleurs et noms ─────────────────────────────────────────────────────────

QColor CamembertDepenses::couleurCategorie(CategorieTransaction cat) {
    switch (cat) {
        case CategorieTransaction::ALIMENTATION: return QColor("#ef5350");
        case CategorieTransaction::LOGEMENT:     return QColor("#42a5f5");
        case CategorieTransaction::TRANSPORT:    return QColor("#66bb6a");
        case CategorieTransaction::SANTE:        return QColor("#ab47bc");
        case CategorieTransaction::LOISIRS:      return QColor("#ffa726");
        case CategorieTransaction::SALAIRE:      return QColor("#26c6da");
        case CategorieTransaction::AUTRE:        return QColor("#78909c");
    }
    return QColor("#78909c");
}

QString CamembertDepenses::nomCategorie(CategorieTransaction cat) {
    switch (cat) {
        case CategorieTransaction::ALIMENTATION: return "Alimentation";
        case CategorieTransaction::LOGEMENT:     return "Logement";
        case CategorieTransaction::TRANSPORT:    return "Transport";
        case CategorieTransaction::SANTE:        return "Santé";
        case CategorieTransaction::LOISIRS:      return "Loisirs";
        case CategorieTransaction::SALAIRE:      return "Salaire";
        case CategorieTransaction::AUTRE:        return "Autre";
    }
    return "Autre";
}

// ─── paintEvent ───────────────────────────────────────────────────────────────

void CamembertDepenses::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);

    int W = width();
    int H = height();

    dessinerFond(p);

    // Calculer le total pour détecter le cas vide
    double total = 0.0;
    for (double v : donnees) total += v;

    if (donnees.isEmpty() || total <= 0.0) {
        dessinerMessageVide(p, W, H);
        return;
    }

    // Zone disque : carré centré dans la moitié gauche du widget
    int taille  = qMin(W / 2, H) - 20;
    int xDisque = (W / 2 - taille) / 2;
    int yDisque = (H - taille) / 2;
    QRectF rectDisque(xDisque, yDisque, taille, taille);

    dessinerCamembert(p, rectDisque, total);
    dessinerLegende(p, W / 2 + 10, total);
}

// ─── Sous-méthodes ────────────────────────────────────────────────────────────

void CamembertDepenses::dessinerFond(QPainter& p) {
    QLinearGradient bg(0, 0, 0, height());
    bg.setColorAt(0.0, QColor(18, 36, 74));
    bg.setColorAt(1.0, QColor(10, 20, 40));
    p.fillRect(rect(), bg);
}

void CamembertDepenses::dessinerCamembert(QPainter& p, const QRectF& rect, double total) {
    // Qt mesure les angles en seizièmes de degré.
    // Départ à 90° (haut du cercle) = 90 * 16 = 1440 unités Qt.
    // Sens trigonométrique positif = sens antihoraire en Qt.
    // On part du haut et on tourne dans le sens horaire → spanAngle négatif.
    int angleDepart = 90 * 16;

    for (auto it = donnees.begin(); it != donnees.end(); ++it) {
        double fraction  = it.value() / total;
        // Conversion fraction → seizièmes de degré, sens horaire (négatif)
        int    spanAngle = -static_cast<int>(std::round(fraction * 360.0 * 16));

        p.setBrush(couleurCategorie(it.key()));
        p.setPen(QPen(QColor(10, 20, 40), 2));  // bordure sombre entre secteurs
        p.drawPie(rect, angleDepart, spanAngle);

        angleDepart += spanAngle;
    }
}

void CamembertDepenses::dessinerLegende(QPainter& p, int xLegende, double total) {
    int y = (height() - static_cast<int>(donnees.size()) * 28) / 2;

    p.setFont(QFont("Arial", 9));

    for (auto it = donnees.begin(); it != donnees.end(); ++it) {
        double pct = (it.value() / total) * 100.0;

        // Carré de couleur
        p.fillRect(xLegende, y + 4, 14, 14, couleurCategorie(it.key()));
        p.setPen(QColor(200, 220, 255));

        // Nom + pourcentage
        QString texte = QString("%1  %2%")
                        .arg(nomCategorie(it.key()))
                        .arg(pct, 0, 'f', 1);
        p.drawText(xLegende + 20, y, width() - xLegende - 20, 22,
                   Qt::AlignVCenter | Qt::AlignLeft, texte);

        y += 28;
    }
}

void CamembertDepenses::dessinerMessageVide(QPainter& p, int W, int H) {
    p.setPen(QColor(100, 130, 180));
    p.setFont(QFont("Arial", 12));
    p.drawText(QRect(0, 0, W, H), Qt::AlignCenter,
               "Aucune dépense enregistrée\nEffectuez des retraits pour voir la répartition");
}