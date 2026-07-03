#pragma once
#include <QWidget>
#include "../../models/CompteBancaire.h"

// Widget de dessin custom : carte bancaire visuelle.
// Dessine avec QPainter : gradient de fond + motif ondulé + données du compte.
// Reçoit un CompteBancaire en construction et un nom de porteur.
// Ne contient aucune logique métier — affichage pur.
class CarteCompte : public QWidget {
    Q_OBJECT

public:
    explicit CarteCompte(const CompteBancaire& compte,
                         const QString& nomPorteur,
                         QWidget* parent = nullptr);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    CompteBancaire compte;
    QString        nomPorteur;

    // Retourne les deux couleurs du gradient selon le type de compte
    static QPair<QColor, QColor> couleursParType(TypeCompte type);

    // Sous-méthodes de dessin
    void dessinerFond(QPainter& p, int W, int H);
    void dessinerMotifOndule(QPainter& p, int W, int H);
    void dessinerDonnees(QPainter& p, int W, int H);
};