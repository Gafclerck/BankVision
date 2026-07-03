#include "CarteCompte.h"
#include <QPainter>
#include <QPainterPath>
#include <QLinearGradient>
#include <QtMath>

CarteCompte::CarteCompte(const CompteBancaire& compte,
                         const QString& nomPorteur,
                         QWidget* parent)
    : QWidget(parent), compte(compte), nomPorteur(nomPorteur)
{
    setFixedSize(240, 145);
    // Fond transparent pour que le QWidget ne peigne pas par-dessus notre dessin
    setAttribute(Qt::WA_OpaquePaintEvent, false);
}

// ─── Couleurs par type ────────────────────────────────────────────────────────

QPair<QColor, QColor> CarteCompte::couleursParType(TypeCompte type) {
    switch (type) {
        case TypeCompte::COURANT:
            return { QColor("#FF6B35"), QColor("#E91E63") };
        case TypeCompte::EPARGNE:
            return { QColor("#7B2FBE"), QColor("#42A5F5") };
        case TypeCompte::PROFESSIONNEL:
            return { QColor("#1565C0"), QColor("#00ACC1") };
    }
    return { QColor("#1565C0"), QColor("#00ACC1") };
}

// ─── paintEvent ───────────────────────────────────────────────────────────────

void CarteCompte::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing, true);

    int W = width();
    int H = height();

    dessinerFond(p, W, H);
    dessinerMotifOndule(p, W, H);
    dessinerDonnees(p, W, H);
}

// ─── Fond avec gradient et coins arrondis ─────────────────────────────────────

void CarteCompte::dessinerFond(QPainter& p, int W, int H) {
    auto [couleur1, couleur2] = couleursParType(compte.getType());

    // Gradient diagonal (haut-gauche → bas-droite) — plus dynamique que vertical
    QLinearGradient grad(0, 0, W, H);
    grad.setColorAt(0.0, couleur1);
    grad.setColorAt(1.0, couleur2);

    // Coins arrondis : on crée un chemin arrondi et on le remplit
    QPainterPath chemin;
    chemin.addRoundedRect(0, 0, W, H, 16, 16);
    p.fillPath(chemin, grad);
}

// ─── Motif ondulé ─────────────────────────────────────────────────────────────
// Simule les courbes sinusoïdales visibles sur les cartes du Dribbble.
// Principe : on dessine plusieurs courbes QPainterPath décalées verticalement,
// avec une opacité faible (blanc semi-transparent) pour l'effet superposé.

void CarteCompte::dessinerMotifOndule(QPainter& p, int W, int H) {
    p.save();  // sauvegarder l'état du painter avant de changer l'opacité

    // Clipper au rectangle arrondi pour que les courbes ne débordent pas
    QPainterPath clip;
    clip.addRoundedRect(0, 0, W, H, 16, 16);
    p.setClipPath(clip);

    // Pen blanc semi-transparent — l'effet ondulé est subtil, pas dominant
    p.setPen(QPen(QColor(255, 255, 255, 30), 1.5));
    p.setBrush(Qt::NoBrush);

    // Dessiner 5 courbes sinusoïdales décalées
    for (int courbe = 0; courbe < 5; ++courbe) {
        QPainterPath chemin;
        double offsetY = H * 0.3 + courbe * 18;  // décalage vertical entre courbes
        double amplitude = H * 0.25;              // hauteur des ondulations
        double longueurOnde = W * 0.6;            // largeur d'une période

        chemin.moveTo(-20, offsetY);

        // On trace la courbe point par point avec quadTo pour des courbes douces
        // Pas de 3 pixels pour une courbe lisse sans être trop lourde en calcul
        for (int x = -20; x <= W + 20; x += 3) {
            // Formule sinusoïdale : y = offsetY + amplitude * sin(2π * x / longueurOnde)
            double y = offsetY + amplitude * qSin(2.0 * M_PI * x / longueurOnde);
            chemin.lineTo(x, y);
        }

        p.drawPath(chemin);
    }

    p.restore();  // restaurer l'état du painter
}

// ─── Données textuelles sur la carte ─────────────────────────────────────────

void CarteCompte::dessinerDonnees(QPainter& p, int W, int H) {
    // Toutes les couleurs de texte sont blanc ou blanc semi-transparent
    // pour rester lisibles sur n'importe quel gradient de fond

    // ── Haut gauche : type de compte ──
    QString typeStr;
    switch (compte.getType()) {
        case TypeCompte::COURANT:       typeStr = "Compte Courant";      break;
        case TypeCompte::EPARGNE:       typeStr = "Compte Épargne";      break;
        case TypeCompte::PROFESSIONNEL: typeStr = "Compte Professionnel"; break;
    }
    p.setPen(QColor(255, 255, 255, 200));
    p.setFont(QFont("Segoe UI", 9, QFont::Normal));
    p.drawText(QRect(16, 14, W - 32, 20), Qt::AlignLeft, typeStr);

    // ── Milieu : IBAN masqué style carte bancaire ──
    // Format : 4 premiers caractères + •••• •••• + 4 derniers
    QString iban = compte.getIBAN();
    QString ibanAffiche;
    if (iban.length() >= 8)
        ibanAffiche = iban.left(4) + "  ••••  ••••  " + iban.right(4);
    else
        ibanAffiche = iban;

    p.setPen(Qt::white);
    p.setFont(QFont("Courier New", 11, QFont::Bold));
    p.drawText(QRect(16, H / 2 - 14, W - 32, 28), Qt::AlignLeft, ibanAffiche);

    // ── Bas gauche : nom du porteur ──
    p.setPen(QColor(255, 255, 255, 220));
    p.setFont(QFont("Segoe UI", 9, QFont::Normal));
    p.drawText(QRect(16, H - 36, W / 2, 20), Qt::AlignLeft,
               nomPorteur.toUpper());

    // ── Bas droite : solde ──
    double solde = compte.getSolde();
    QString soldeStr = QString("%1 FCFA").arg(solde, 0, 'f', 0);

    // Rouge si solde négatif, blanc sinon — spec 6.2.2
    QColor couleurSolde = (solde < 0) ? QColor("#ef5350") : Qt::white;
    p.setPen(couleurSolde);
    p.setFont(QFont("Segoe UI", 10, QFont::Bold));
    p.drawText(QRect(W / 2, H - 36, W / 2 - 14, 20),
    Qt::AlignRight, soldeStr);
}