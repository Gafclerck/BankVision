#pragma once
#include <QWidget>
#include <QTabWidget>
#include <QComboBox>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include "../controllers/OperationController.h"
#include "../controllers/AuthController.h"

class PageOperations : public QWidget {
    Q_OBJECT

public:
    explicit PageOperations(AuthController* auth, QWidget* parent = nullptr);
    void rafraichir();  // appelé à chaque fois qu'on affiche la page

private slots:
    void onDeposer();
    void onRetirer();
    void onVirer();
    void onSimulerPret();
    void onDemanderPret();

private:
    AuthController* authController;

    // Onglets
    QTabWidget* onglets;

    // --- Onglet Dépôt ---
    QComboBox*      comboCompteDepot;
    QDoubleSpinBox* montantDepot;
    QLineEdit*      descDepot;
    QPushButton*    btnDeposer;
    QLabel*         labelResultatDepot;

    // --- Onglet Retrait ---
    QComboBox*      comboCompteRetrait;
    QDoubleSpinBox* montantRetrait;
    QLineEdit*      descRetrait;
    QComboBox*      comboCategorie;
    QPushButton*    btnRetirer;
    QLabel*         labelResultatRetrait;

    // --- Onglet Virement ---
    QComboBox*      comboCompteSource;
    QLineEdit*      champIbanDest;
    QDoubleSpinBox* montantVirement;
    QLineEdit*      descVirement;
    QPushButton*    btnVirer;
    QLabel*         labelResultatVirement;

    // --- Onglet Prêt ---
    QDoubleSpinBox* montantPret;
    QDoubleSpinBox* tauxPret;
    QSpinBox*       dureePret;
    QPushButton*    btnSimuler;
    QPushButton*    btnDemanderPret;
    QLabel*         labelSimulation;
    QComboBox*      comboComptePret;
    // QWidget* pageComptes;
    // // --- Widgets de la page Comptes ---
    // QWidget*       zoneComptesPage;
    // QPushButton*   btnNouveauCompte;

    // Construction
    QWidget* construireOngletDepot();
    QWidget* construireOngletRetrait();
    QWidget* construireOngletVirement();
    QWidget* construireOngletPret();
    // void construirePageComptes();
    // void rafraichirPageComptes();
    // void chargerComptes();

    // Helpers
    //QWidget* creerCarteCompte(const CompteBancaire& compte);
    void remplirComboComptes(QComboBox* combo);
    void afficherResultat(QLabel* label, const QString& msg, bool succes);
};