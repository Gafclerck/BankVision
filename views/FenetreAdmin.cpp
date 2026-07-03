#include "FenetreAdmin.h"
#include "FenetreConnexion.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QFileDialog>
#include <QMessageBox>
#include <QApplication>
#include <QScreen>
#include <QDate>
#include <QVector>

FenetreAdmin::FenetreAdmin(AuthController* auth, QWidget* parent)
    : QMainWindow(parent), authController(auth)
{
    construireInterface();
    chargerClients();
    chargerDemandes();

    QScreen* ecran = QApplication::primaryScreen();
    move(ecran->availableGeometry().center() - rect().center());
}

void FenetreAdmin::construireInterface() {
    setWindowTitle("BankVision - Administration");
    setMinimumSize(900, 600);
    resize(1100, 680);

    QWidget* central = new QWidget(this);
    setCentralWidget(central);

    QVBoxLayout* layout = new QVBoxLayout(central);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(0);

    // ── Barre supérieure ──
    QWidget* barre = new QWidget(central);
    barre->setStyleSheet("background-color: #081420; border-bottom: 1px solid #1a2e48;");
    barre->setFixedHeight(56);

    QHBoxLayout* layoutBarre = new QHBoxLayout(barre);
    layoutBarre->setContentsMargins(24, 0, 24, 0);

    QLabel* titre = new QLabel("<b style='color:#4fc3f7;'>Bank</b>"
                               "<b style='color:#e8edf2;'>Vision</b>"
                               "<span style='color:#4a7090;'> — Administration</span>",
                               barre);
    titre->setStyleSheet("font-size: 16px; background: transparent;");
    layoutBarre->addWidget(titre);
    layoutBarre->addStretch();

    btnDeconnexion = new QPushButton("Déconnexion", barre);
    btnDeconnexion->setObjectName("btnDeconnexion");
    btnDeconnexion->setFixedHeight(34);
    btnDeconnexion->setCursor(Qt::PointingHandCursor);
    layoutBarre->addWidget(btnDeconnexion);
    layout->addWidget(barre);

    // ── Onglets ──
    onglets = new QTabWidget(central);
    onglets->setObjectName("onglets");
    onglets->addTab(construireOngletClients(),  "  Clients & Comptes  ");
    onglets->addTab(construireOngletDemandes(), "  Demandes de prêt  ");
    onglets->addTab(construireOngletRapport(),  "  Rapport PDF  ");
    layout->addWidget(onglets, 1);

    connect(btnDeconnexion, &QPushButton::clicked,
            this, &FenetreAdmin::onDeconnexion);
}

// ─── Onglet Clients & Comptes ─────────────────────────────────────────────────

QWidget* FenetreAdmin::construireOngletClients() {
    QWidget* page = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(page);
    layout->setContentsMargins(24, 20, 24, 20);
    layout->setSpacing(14);

    QLabel* titre = new QLabel("Liste des clients et comptes", page);
    titre->setObjectName("titrePage");
    layout->addWidget(titre);

    tableClients = new QTableWidget(0, 5, page);
    tableClients->setHorizontalHeaderLabels({
        "Nom", "Prénom", "Email", "Téléphone", "Comptes"
    });
    tableClients->horizontalHeader()->setStretchLastSection(true);
    tableClients->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tableClients->setSelectionBehavior(QAbstractItemView::SelectRows);
    tableClients->setAlternatingRowColors(true);
    tableClients->verticalHeader()->setVisible(false);
    tableClients->verticalHeader()->setDefaultSectionSize(44);
    tableClients->setShowGrid(false);
    layout->addWidget(tableClients, 1);

    return page;
}

// ─── Onglet Demandes de prêt ──────────────────────────────────────────────────

QWidget* FenetreAdmin::construireOngletDemandes() {
    QWidget* page = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(page);
    layout->setContentsMargins(24, 20, 24, 20);
    layout->setSpacing(14);

    QLabel* titre = new QLabel("Demandes de prêt en attente", page);
    titre->setObjectName("titrePage");
    layout->addWidget(titre);

    tableDemandes = new QTableWidget(0, 6, page);
    tableDemandes->setHorizontalHeaderLabels({
        "Date", "Client ID", "IBAN", "Montant", "Taux", "Durée"
    });
    tableDemandes->horizontalHeader()->setStretchLastSection(false);
    tableDemandes->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    tableDemandes->setEditTriggers(QAbstractItemView::NoEditTriggers);
    tableDemandes->setSelectionBehavior(QAbstractItemView::SelectRows);
    tableDemandes->setAlternatingRowColors(true);
    tableDemandes->verticalHeader()->setVisible(false);
    tableDemandes->verticalHeader()->setDefaultSectionSize(44);
    tableDemandes->setShowGrid(false);
    layout->addWidget(tableDemandes, 1);

    // Boutons Valider / Rejeter
    QHBoxLayout* layoutBtns = new QHBoxLayout();
    layoutBtns->addStretch();

    QPushButton* btnValider = new QPushButton("✓  Valider la demande", page);
    btnValider->setObjectName("boutonPrimaire");
    btnValider->setFixedHeight(38);
    btnValider->setCursor(Qt::PointingHandCursor);

    QPushButton* btnRejeter = new QPushButton("✗  Rejeter la demande", page);
    btnRejeter->setFixedHeight(38);
    btnRejeter->setCursor(Qt::PointingHandCursor);
    btnRejeter->setStyleSheet(
        "QPushButton { background-color: #1e0a0a; color: #ef5350;"
        "border: 1.5px solid #4a1515; border-radius: 10px; padding: 0 20px; }"
        "QPushButton:hover { background-color: #2a0a0a; border-color: #ef5350; }"
    );

    layoutBtns->addWidget(btnRejeter);
    layoutBtns->addWidget(btnValider);
    layout->addLayout(layoutBtns);

    connect(btnValider, &QPushButton::clicked, this, &FenetreAdmin::onValiderDemande);
    connect(btnRejeter, &QPushButton::clicked, this, &FenetreAdmin::onRejeterDemande);

    return page;
}

// ─── Onglet Rapport PDF ───────────────────────────────────────────────────────

QWidget* FenetreAdmin::construireOngletRapport() {
    QWidget* page = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(page);
    layout->setContentsMargins(24, 20, 24, 20);
    layout->setSpacing(16);
    layout->setAlignment(Qt::AlignTop);

    QLabel* titre = new QLabel("Générer un rapport PDF mensuel", page);
    titre->setObjectName("titrePage");
    layout->addWidget(titre);

    // Sélecteur client
    QLabel* lblClient = new QLabel("Client :", page);
    lblClient->setStyleSheet("color: #6a8aaa; font-weight: 600; font-size: 13px;");
    layout->addWidget(lblClient);

    comboClients = new QComboBox(page);
    layout->addWidget(comboClients);

    // Sélecteurs mois / année
    QHBoxLayout* layoutDate = new QHBoxLayout();

    QLabel* lblMois = new QLabel("Mois :", page);
    lblMois->setStyleSheet("color: #6a8aaa; font-weight: 600; font-size: 13px;");
    spinMois = new QSpinBox(page);
    spinMois->setRange(1, 12);
    spinMois->setValue(QDate::currentDate().month());
    spinMois->setFixedWidth(80);

    QLabel* lblAnnee = new QLabel("Année :", page);
    lblAnnee->setStyleSheet("color: #6a8aaa; font-weight: 600; font-size: 13px;");
    spinAnnee = new QSpinBox(page);
    spinAnnee->setRange(2020, 2100);
    spinAnnee->setValue(QDate::currentDate().year());
    spinAnnee->setFixedWidth(100);

    layoutDate->addWidget(lblMois);
    layoutDate->addWidget(spinMois);
    layoutDate->addSpacing(20);
    layoutDate->addWidget(lblAnnee);
    layoutDate->addWidget(spinAnnee);
    layoutDate->addStretch();
    layout->addLayout(layoutDate);

    layout->addSpacing(10);

    QPushButton* btnGenerer = new QPushButton("Générer le rapport PDF", page);
    btnGenerer->setObjectName("boutonPrimaire");
    btnGenerer->setFixedHeight(42);
    btnGenerer->setFixedWidth(220);
    btnGenerer->setCursor(Qt::PointingHandCursor);
    layout->addWidget(btnGenerer);

    labelResultatPDF = new QLabel("", page);
    labelResultatPDF->setWordWrap(true);
    labelResultatPDF->hide();
    layout->addWidget(labelResultatPDF);

    connect(btnGenerer, &QPushButton::clicked, this, &FenetreAdmin::onGenererPDF);

    return page;
}

// ─── Chargement des données ───────────────────────────────────────────────────

void FenetreAdmin::chargerClients() {
    QVector<Client> clients = AdminController::getInstance()->getClients();
    tableClients->setRowCount(0);
    comboClients->clear();

    for (const Client& c : clients) {
        // Ignorer le compte admin dans la liste
        if (c.getIsAdmin()) continue;

        int ligne = tableClients->rowCount();
        tableClients->insertRow(ligne);
        tableClients->setItem(ligne, 0, new QTableWidgetItem(c.getNom()));
        tableClients->setItem(ligne, 1, new QTableWidgetItem(c.getPrenom()));
        tableClients->setItem(ligne, 2, new QTableWidgetItem(c.getEmail()));
        tableClients->setItem(ligne, 3, new QTableWidgetItem(c.getTelephone()));

        // Comptes du client : liste les IBANs
        QVector<CompteBancaire> comptes = AdminController::getInstance()->getComptesClient(c.getId());
        QStringList ibans;
        for (const CompteBancaire& compte : comptes)
            ibans.append(compte.getIBAN().right(6));
        tableClients->setItem(ligne, 4,
            new QTableWidgetItem(ibans.isEmpty() ? "Aucun" : ibans.join(", ")));

        // Remplir aussi le combo pour le rapport PDF
        comboClients->addItem(
            c.getPrenom() + " " + c.getNom(),
            c.getId()
        );
    }
}

void FenetreAdmin::chargerDemandes() {
    QVector<DemandePret> demandes =
        AdminController::getInstance()->getDemandesPretEnAttente();
    tableDemandes->setRowCount(0);

    for (const DemandePret& d : demandes) {
        int ligne = tableDemandes->rowCount();
        tableDemandes->insertRow(ligne);
        tableDemandes->setItem(ligne, 0,
            new QTableWidgetItem(d.date.toString("dd/MM/yyyy HH:mm")));
        tableDemandes->setItem(ligne, 1,
            new QTableWidgetItem(QString::number(d.idClient)));
        tableDemandes->setItem(ligne, 2,
            new QTableWidgetItem(d.iban.right(6)));
        tableDemandes->setItem(ligne, 3,
            new QTableWidgetItem(
                QString::number(d.montant, 'f', 0) + " FCFA"));
        tableDemandes->setItem(ligne, 4,
            new QTableWidgetItem(
                QString::number(d.taux, 'f', 2) + " %"));
        tableDemandes->setItem(ligne, 5,
            new QTableWidgetItem(
                QString::number(d.dureeMois) + " mois"));

        // Stocker l'id de la demande dans le userData de la première colonne
        // pour pouvoir le retrouver lors de la validation/rejet
        tableDemandes->item(ligne, 0)->setData(
            Qt::UserRole, d.id
        );
    }
}

// ─── Slots ───────────────────────────────────────────────────────────────────

void FenetreAdmin::onValiderDemande() {
    int ligne = tableDemandes->currentRow();
    if (ligne < 0) {
        QMessageBox::warning(this, "Sélection requise",
            "Sélectionnez une demande dans le tableau.");
        return;
    }

    int idDemande = tableDemandes->item(ligne, 0)
                    ->data(Qt::UserRole).toInt();

    int rep = QMessageBox::question(this, "Confirmer la validation",
        "Valider cette demande de prêt ?\nLe montant sera crédité immédiatement.",
        QMessageBox::Yes | QMessageBox::No);
    if (rep != QMessageBox::Yes) return;

    if (AdminController::getInstance()->validerDemande(idDemande)) {
        QMessageBox::information(this, "Succès",
            "Demande validée. Le compte a été crédité.");
        chargerDemandes();
    } else {
        QMessageBox::critical(this, "Erreur",
            "Impossible de valider la demande.");
    }
}

void FenetreAdmin::onRejeterDemande() {
    int ligne = tableDemandes->currentRow();
    if (ligne < 0) {
        QMessageBox::warning(this, "Sélection requise",
            "Sélectionnez une demande dans le tableau.");
        return;
    }

    int idDemande = tableDemandes->item(ligne, 0)
                    ->data(Qt::UserRole).toInt();

    int rep = QMessageBox::question(this, "Confirmer le rejet",
        "Rejeter cette demande de prêt ?",
        QMessageBox::Yes | QMessageBox::No);
    if (rep != QMessageBox::Yes) return;

    if (AdminController::getInstance()->rejeterDemande(idDemande)) {
        QMessageBox::information(this, "Demande rejetée",
            "La demande a été rejetée.");
        chargerDemandes();
    } else {
        QMessageBox::critical(this, "Erreur",
            "Impossible de rejeter la demande.");
    }
}

void FenetreAdmin::onGenererPDF() {
    if (comboClients->count() == 0) {
        QMessageBox::warning(this, "Aucun client",
            "Aucun client disponible pour générer un rapport.");
        return;
    }

    int idClient = comboClients->currentData().toInt();
    int mois     = spinMois->value();
    int annee    = spinAnnee->value();

    QString cheminFichier = QFileDialog::getSaveFileName(
        this, "Enregistrer le rapport PDF",
        QString("rapport_%1_%2.pdf").arg(mois).arg(annee),
        "PDF (*.pdf)"
    );
    if (cheminFichier.isEmpty()) return;

    if (AdminController::getInstance()->genererRapportPDF(
            idClient, mois, annee, cheminFichier)) {
        labelResultatPDF->setText(
            "✓ Rapport généré : " + cheminFichier
        );
        labelResultatPDF->setStyleSheet(
            "color: #66bb6a; font-size: 13px; font-weight: 600;"
        );
        labelResultatPDF->show();
    } else {
        labelResultatPDF->setText("✗ Erreur lors de la génération.");
        labelResultatPDF->setStyleSheet("color: #ef5350; font-size: 13px;");
        labelResultatPDF->show();
    }
}

void FenetreAdmin::onDeconnexion() {
    authController->logout();
    FenetreConnexion* connexion = new FenetreConnexion(authController);
    connexion->show();
    this->close();
}