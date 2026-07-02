#pragma once
#include <QMainWindow>
#include <QStackedWidget>
#include <QPushButton>
#include <QLabel>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include "../controllers/AuthController.h"
#include "../controllers/CompteController.h"
#include "../controllers/OperationController.h"
#include "../models/CompteBancaire.h"
#include "PageOperations.h"
#include "FenetreStatistiques.h"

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
    void onNouveauCompte();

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
    QWidget*       zoneComptes;
    QTableWidget*  tableTransactions;
    QPushButton*   btnExportCSV;

    // --- Widgets de la page Comptes ---
    QWidget*       zoneComptesPage;
    QPushButton*   btnNouveauCompte;

    // --- Page Opérations ---
    PageOperations* pageOpsWidget = nullptr;

    // --- Page Statistiques ---
    FenetreStatistiques* pageStatsWidget = nullptr;

    // --- Construction ---
    void construireInterface();
    void construireNavigation();
    void construireDashboard();
    void construirePageComptes();
    void construirePageVide(QWidget* page, const QString& titre);

    // --- Chargement des données ---
    void chargerComptes();
    void chargerTransactions(const QString& iban);
    void rafraichirPageComptes();

    // --- Helpers visuels ---
    QWidget* creerCarteCompte(const CompteBancaire& compte);
    void     mettreAJourBoutonActif(QPushButton* boutonActif);
};
