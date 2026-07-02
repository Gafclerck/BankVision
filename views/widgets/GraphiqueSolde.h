#pragma once
#include <QWidget>
#include <QVector>
#include <QString>

// Widget de dessin custom : courbe d'évolution du solde sur N mois.
// Hérite de QWidget et surcharge paintEvent() — pattern Qt standard
// pour tout dessin custom à la main avec QPainter.
// Ne connaît pas StatController : il reçoit uniquement des données brutes
// via setValeurs() et setLabels(), ce qui respecte le MVC.
class GraphiqueSolde : public QWidget {
    Q_OBJECT

public:
    explicit GraphiqueSolde(QWidget* parent = nullptr);

    // Injecter les soldes mensuels (un double par mois, ordre chronologique)
    void setValeurs(const QVector<double>& valeurs);

    // Injecter les labels de l'axe X (ex: "Jan 2026", "Fév 2026"...)
    void setLabels(const QVector<QString>& labels);

protected:
    // Qt appelle cette méthode automatiquement quand le widget doit se redessiner
    void paintEvent(QPaintEvent* event) override;

private:
    QVector<double>  valeurs;
    QVector<QString> labels;

    // Constantes visuelles — centralisées ici pour faciliter les ajustements
    static constexpr int MARGE_GAUCHE  = 70;  // espace pour les valeurs axe Y
    static constexpr int MARGE_DROITE  = 20;
    static constexpr int MARGE_HAUT    = 30;
    static constexpr int MARGE_BAS     = 40;  // espace pour les labels axe X

    // Sous-méthodes de dessin — décomposer paintEvent en responsabilités claires
    void dessinerFond(QPainter& p);
    void dessinerAxes(QPainter& p, int W, int H, double minV, double maxV);
    void dessinerCourbe(QPainter& p, int W, int H, double minV, double maxV);
    void dessinerPoints(QPainter& p, int W, int H, double minV, double maxV);
    void dessinerMessageVide(QPainter& p, int W, int H);
};