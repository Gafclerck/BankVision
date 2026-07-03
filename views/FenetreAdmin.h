#pragma once
#include <QMainWindow>
#include <QTabWidget>
#include <QTableWidget>
#include <QPushButton>
#include <QComboBox>
#include <QSpinBox>
#include <QLabel>
#include "../controllers/AdminController.h"
#include "../controllers/AuthController.h"

class FenetreAdmin : public QMainWindow {
    Q_OBJECT

public:
    explicit FenetreAdmin(AuthController* auth, QWidget* parent = nullptr);

private slots:
    void onValiderDemande();
    void onRejeterDemande();
    void onGenererPDF();
    void onDeconnexion();

private:
    AuthController* authController;

    QTabWidget*   onglets;
    QTableWidget* tableClients;
    QTableWidget* tableDemandes;
    QComboBox*    comboClients;   // sélecteur client pour le rapport PDF
    QSpinBox*     spinMois;
    QSpinBox*     spinAnnee;
    QLabel*       labelResultatPDF;
    QPushButton*  btnDeconnexion;

    void construireInterface();
    QWidget* construireOngletClients();
    QWidget* construireOngletDemandes();
    QWidget* construireOngletRapport();

    void chargerClients();
    void chargerDemandes();
};