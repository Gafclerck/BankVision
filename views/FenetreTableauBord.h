#pragma once
#include <QMainWindow>
#include <QStackedWidget>
#include <QPushButton>
#include <QLabel>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include "../controllers/AuthController.h"
#include "../models/CompteBancaire.h"

class FenetreTableauBord : public QMainWindow {
    Q_OBJECT

public:
    explicit FenetreTableauBord(AuthController* controller, QWidget* parent = nullptr);

private slots:
    void afficherDashboard();
    void afficherComptes();
    void afficherOperations();
    void afficherStatistiques();
    void onDeconnexion();
    void onExportCSV();

private:
    AuthController* authController;

    // --- Structure principale ---
    QWidget*       widgetCentral;
    QHBoxLayout*   layoutPrincipal;

    // Panneau gauche : navigation
    QWidget*       panneauNav;
    QVBoxLayout*   layoutNav;
    QLabel*        labelNomClient;
    QPushButton*   btnDashboard;
    QPushButton*   btnComptes;
    QPushButton*   btnOperations;
    QPushButton*   btnStatistiques;
    QPushButton*   btnDeconnexion;

    // Panneau droit : contenu changeant
    QStackedWidget* stackedWidget;

    // --- Écrans (pages du QStackedWidget) ---
    QWidget* pageDashboard;
    QWidget* pageComptes;
    QWidget* pageOperations;
    QWidget* pageStatistiques;

    // --- Widgets du Dashboard ---
    QWidget*       zoneComptes;   // affiche les cartes de comptes
    QTableWidget*  tableTransactions;
    QPushButton*   btnExportCSV;

    // --- Construction ---
    void construireInterface();
    void construireNavigation();
    void construireDashboard();
    void construirePageVide(QWidget* page, const QString& titre);
    void appliquerStyle();

    // --- Chargement des données ---
    void chargerComptes();
    void chargerTransactions(const QString& iban);

    // --- Helpers visuels ---
    QWidget* creerCarteCompte(const CompteBancaire& compte);
    void     mettreAJourBoutonActif(QPushButton* boutonActif);
};
