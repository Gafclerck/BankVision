#include "FenetreTableauBord.h"
#include "../data/DataManager.h"
#include <QScrollArea>
#include <QFileDialog>
#include <QTextStream>
#include <QMessageBox>
#include <QApplication>
#include <QScreen>
#include <QDebug>
#include <QFrame>
#include <QHeaderView>

// ─── Constructeur ─────────────────────────────────────────────────────────────

FenetreTableauBord::FenetreTableauBord(AuthController* controller, QWidget* parent)
    : QMainWindow(parent), authController(controller)
{
    construireInterface();
    appliquerStyle();
    chargerComptes();

    // Centrer la fenêtre
    QScreen* ecran = QApplication::primaryScreen();
    move(ecran->availableGeometry().center() - rect().center());
}

// ─── Construction de l'interface ──────────────────────────────────────────────

void FenetreTableauBord::construireInterface() {
    setWindowTitle("BankVision");
    setMinimumSize(1000, 650);
    resize(1200, 720);

    widgetCentral = new QWidget(this);
    setCentralWidget(widgetCentral);

    layoutPrincipal = new QHBoxLayout(widgetCentral);
    layoutPrincipal->setSpacing(0);
    layoutPrincipal->setContentsMargins(0, 0, 0, 0);

    construireNavigation();

    // Panneau droit : QStackedWidget
    stackedWidget = new QStackedWidget(this);

    // Créer les pages
    pageDashboard    = new QWidget();
    pageComptes      = new QWidget();
    pageOperations   = new QWidget();
    pageStatistiques = new QWidget();

    construireDashboard();
    construirePageVide(pageComptes,      "Gestion des Comptes");
    construirePageVide(pageOperations,   "Opérations Bancaires");
    construirePageVide(pageStatistiques, "Statistiques");

    stackedWidget->addWidget(pageDashboard);      // index 0
    stackedWidget->addWidget(pageComptes);         // index 1
    stackedWidget->addWidget(pageOperations);      // index 2
    stackedWidget->addWidget(pageStatistiques);    // index 3

    layoutPrincipal->addWidget(panneauNav);
    layoutPrincipal->addWidget(stackedWidget, 1); // 1 = prend tout l'espace restant

    // Afficher le dashboard par défaut
    stackedWidget->setCurrentWidget(pageDashboard);
    mettreAJourBoutonActif(btnDashboard);
}

void FenetreTableauBord::construireNavigation() {
    panneauNav = new QWidget(this);
    panneauNav->setObjectName("panneauNav");
    panneauNav->setFixedWidth(220);

    layoutNav = new QVBoxLayout(panneauNav);
    layoutNav->setSpacing(8);
    layoutNav->setContentsMargins(16, 30, 16, 20);

    // Nom du client connecté
    QString nomComplet = authController->getCurrentUser().getPrenom()
                       + " " + authController->getCurrentUser().getNom();
    labelNomClient = new QLabel(nomComplet, this);
    labelNomClient->setObjectName("labelNomClient");
    labelNomClient->setWordWrap(true);
    labelNomClient->setAlignment(Qt::AlignCenter);
    layoutNav->addWidget(labelNomClient);

    // Séparateur
    QFrame* separateur = new QFrame();
    separateur->setFrameShape(QFrame::HLine);
    separateur->setObjectName("separateur");
    layoutNav->addWidget(separateur);
    layoutNav->addSpacing(10);

    // Boutons de navigation
    btnDashboard    = new QPushButton("  Dashboard",    this);
    btnComptes      = new QPushButton("  Mes Comptes",  this);
    btnOperations   = new QPushButton("  Opérations",   this);
    btnStatistiques = new QPushButton("  Statistiques", this);

    for (QPushButton* btn : {btnDashboard, btnComptes, btnOperations, btnStatistiques}) {
        btn->setObjectName("btnNav");
        btn->setFixedHeight(44);
        btn->setCursor(Qt::PointingHandCursor);
        layoutNav->addWidget(btn);
    }

    layoutNav->addStretch();

    // Bouton déconnexion en bas
    btnDeconnexion = new QPushButton("  Déconnexion", this);
    btnDeconnexion->setObjectName("btnDeconnexion");
    btnDeconnexion->setFixedHeight(44);
    btnDeconnexion->setCursor(Qt::PointingHandCursor);
    layoutNav->addWidget(btnDeconnexion);

    // Connexions signaux → slots
    connect(btnDashboard,    &QPushButton::clicked, this, &FenetreTableauBord::afficherDashboard);
    connect(btnComptes,      &QPushButton::clicked, this, &FenetreTableauBord::afficherComptes);
    connect(btnOperations,   &QPushButton::clicked, this, &FenetreTableauBord::afficherOperations);
    connect(btnStatistiques, &QPushButton::clicked, this, &FenetreTableauBord::afficherStatistiques);
    connect(btnDeconnexion,  &QPushButton::clicked, this, &FenetreTableauBord::onDeconnexion);
}

void FenetreTableauBord::construireDashboard() {
    QVBoxLayout* layout = new QVBoxLayout(pageDashboard);
    layout->setContentsMargins(30, 30, 30, 20);
    layout->setSpacing(20);

    // Titre
    QLabel* titre = new QLabel("Tableau de Bord", pageDashboard);
    titre->setObjectName("titrePage");
    layout->addWidget(titre);

    // Zone des cartes de comptes (scrollable)
    QScrollArea* scrollComptes = new QScrollArea();
    scrollComptes->setWidgetResizable(true);
    scrollComptes->setFixedHeight(180);
    scrollComptes->setObjectName("scrollComptes");
    scrollComptes->setHorizontalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    scrollComptes->setVerticalScrollBarPolicy(Qt::ScrollBarAlwaysOff);

    zoneComptes = new QWidget();
    zoneComptes->setObjectName("zoneComptes");
    // Layout horizontal : les cartes s'affichent côte à côte
    new QHBoxLayout(zoneComptes);
    scrollComptes->setWidget(zoneComptes);
    layout->addWidget(scrollComptes);

    // Titre tableau transactions
    QLabel* titreTransactions = new QLabel("Dernières transactions", pageDashboard);
    titreTransactions->setObjectName("sousTitre");
    layout->addWidget(titreTransactions);

    // Tableau des transactions
    tableTransactions = new QTableWidget(0, 5, pageDashboard);
    tableTransactions->setHorizontalHeaderLabels({"Date", "Type", "Montant", "Solde après", "Description"});
    tableTransactions->horizontalHeader()->setStretchLastSection(true);
    tableTransactions->setEditTriggers(QAbstractItemView::NoEditTriggers); // lecture seule
    tableTransactions->setSelectionBehavior(QAbstractItemView::SelectRows);
    tableTransactions->setAlternatingRowColors(true);
    tableTransactions->verticalHeader()->setVisible(false);
    layout->addWidget(tableTransactions, 1);

    // Bouton Export CSV
    btnExportCSV = new QPushButton("Exporter CSV", pageDashboard);
    btnExportCSV->setObjectName("btnExport");
    btnExportCSV->setFixedWidth(160);
    layout->addWidget(btnExportCSV, 0, Qt::AlignRight);

    connect(btnExportCSV, &QPushButton::clicked, this, &FenetreTableauBord::onExportCSV);
}

void FenetreTableauBord::construirePageVide(QWidget* page, const QString& titre) {
    QVBoxLayout* layout = new QVBoxLayout(page);
    layout->setContentsMargins(30, 30, 30, 20);

    QLabel* labelTitre = new QLabel(titre, page);
    labelTitre->setObjectName("titrePage");
    layout->addWidget(labelTitre);

    QLabel* labelPlaceholder = new QLabel("Module en construction...", page);
    labelPlaceholder->setObjectName("placeholder");
    labelPlaceholder->setAlignment(Qt::AlignCenter);
    layout->addWidget(labelPlaceholder, 1);
}

// ─── Style ────────────────────────────────────────────────────────────────────

void FenetreTableauBord::appliquerStyle() {
    setStyleSheet(R"(
        QMainWindow, QWidget {
            background-color: #0d1b2a;
            color: #e0e0e0;
        }
        #panneauNav {
            background-color: #0a1628;
            border-right: 1px solid #1e3a5f;
        }
        #labelNomClient {
            color: #4fc3f7;
            font-size: 14px;
            font-weight: bold;
            padding: 10px 0;
        }
        #separateur {
            color: #1e3a5f;
        }
        #btnNav {
            background-color: transparent;
            color: #b0bec5;
            border: none;
            border-radius: 8px;
            text-align: left;
            padding-left: 12px;
            font-size: 14px;
        }
        #btnNav:hover {
            background-color: #1b2a3b;
            color: #e0e0e0;
        }
        #btnNav[actif="true"] {
            background-color: #1e3a5f;
            color: #4fc3f7;
            font-weight: bold;
        }
        #btnDeconnexion {
            background-color: transparent;
            color: #ef5350;
            border: 1px solid #ef5350;
            border-radius: 8px;
            text-align: left;
            padding-left: 12px;
            font-size: 14px;
        }
        #btnDeconnexion:hover {
            background-color: #ef5350;
            color: white;
        }
        #titrePage {
            font-size: 22px;
            font-weight: bold;
            color: #4fc3f7;
        }
        #sousTitre {
            font-size: 16px;
            color: #90caf9;
        }
        #placeholder {
            font-size: 16px;
            color: #546e7a;
        }
        QTableWidget {
            background-color: #0a1628;
            border: 1px solid #1e3a5f;
            border-radius: 8px;
            gridline-color: #1e3a5f;
        }
        QTableWidget::item {
            padding: 6px;
        }
        QTableWidget::item:selected {
            background-color: #1e3a5f;
        }
        QHeaderView::section {
            background-color: #1b2a3b;
            color: #90caf9;
            padding: 8px;
            border: none;
            font-weight: bold;
        }
        QTableWidget::item:alternate {
            background-color: #0f2035;
        }
        #btnExport {
            background-color: #1e3a5f;
            color: #4fc3f7;
            border: 1px solid #4fc3f7;
            border-radius: 6px;
            padding: 8px;
            font-size: 13px;
        }
        #btnExport:hover {
            background-color: #4fc3f7;
            color: #0d1b2a;
        }
        #scrollComptes {
            border: none;
            background-color: transparent;
        }
        #zoneComptes {
            background-color: transparent;
        }
    )");
}

// ─── Chargement des données ───────────────────────────────────────────────────

void FenetreTableauBord::chargerComptes() {
    int idClient = authController->getCurrentUser().getId();
    QVector<CompteBancaire> comptes = DataManager::instance().getComptesParClient(idClient);

    // Vider la zone avant de la reremplir
    QLayout* layoutZone = zoneComptes->layout();
    QLayoutItem* item;
    while ((item = layoutZone->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item;
    }

    if (comptes.isEmpty()) {
        QLabel* labelVide = new QLabel("Aucun compte trouvé.\nContactez votre conseiller.", zoneComptes);
        labelVide->setAlignment(Qt::AlignCenter);
        labelVide->setStyleSheet("color: #546e7a; font-size: 14px;");
        layoutZone->addWidget(labelVide);
        return;
    }

    for (const CompteBancaire& compte : comptes) {
        layoutZone->addWidget(creerCarteCompte(compte));
    }

    // Charger les transactions du premier compte par défaut
    chargerTransactions(comptes.first().getIBAN());
}

void FenetreTableauBord::chargerTransactions(const QString& iban) {
    QVector<Transaction> transactions = DataManager::instance().getTransactions(iban, 30);

    tableTransactions->setRowCount(0); // vider le tableau

    for (const Transaction& t : transactions) {
        int ligne = tableTransactions->rowCount();
        tableTransactions->insertRow(ligne);

        tableTransactions->setItem(ligne, 0,
            new QTableWidgetItem(t.date.toString("dd/MM/yyyy HH:mm")));
        tableTransactions->setItem(ligne, 1,
            new QTableWidgetItem(t.type));

        // Montant coloré : vert pour dépôt, rouge pour retrait
        QTableWidgetItem* itemMontant = new QTableWidgetItem(
            QString::number(t.montant, 'f', 2) + " FCFA");
        if (t.type == "depot" || t.type == "virement_entrant") {
            itemMontant->setForeground(QColor("#66bb6a")); // vert
        } else {
            itemMontant->setForeground(QColor("#ef5350")); // rouge
        }
        tableTransactions->setItem(ligne, 2, itemMontant);

        tableTransactions->setItem(ligne, 3,
            new QTableWidgetItem(QString::number(t.soldeApres, 'f', 2) + " FCFA"));
        tableTransactions->setItem(ligne, 4,
            new QTableWidgetItem(t.description));
    }
}

QWidget* FenetreTableauBord::creerCarteCompte(const CompteBancaire& compte) {
    QWidget* carte = new QWidget();
    carte->setObjectName("carteCompte");
    carte->setFixedSize(200, 130);

    QVBoxLayout* layout = new QVBoxLayout(carte);
    layout->setContentsMargins(16, 12, 16, 12);

    // Type de compte
    QString typeStr;
    switch (compte.getType()) {
        case TypeCompte::COURANT:       typeStr = "Compte Courant"; break;
        case TypeCompte::EPARGNE:       typeStr = "Compte Épargne"; break;
        case TypeCompte::PROFESSIONNEL: typeStr = "Compte Pro";     break;
    }
    QLabel* labelType = new QLabel(typeStr, carte);
    labelType->setStyleSheet("color: #90caf9; font-size: 12px;");
    layout->addWidget(labelType);

    // IBAN abrégé
    QString ibanAbrege = compte.getIBAN().left(8) + "..." + compte.getIBAN().right(4);
    QLabel* labelIban = new QLabel(ibanAbrege, carte);
    labelIban->setStyleSheet("color: #546e7a; font-size: 11px;");
    layout->addWidget(labelIban);

    layout->addStretch();

    // Solde avec couleur selon valeur
    double solde = compte.getSolde();
    QLabel* labelSolde = new QLabel(QString::number(solde, 'f', 2) + " FCFA", carte);
    labelSolde->setStyleSheet(
        QString("font-size: 16px; font-weight: bold; color: %1;")
            .arg(solde < 0 ? "#ef5350" : "#66bb6a")  // rouge si négatif, vert sinon
    );
    layout->addWidget(labelSolde);

    carte->setStyleSheet(
        "#carteCompte {"
        "  background-color: #1b2a3b;"
        "  border: 1px solid #1e3a5f;"
        "  border-radius: 12px;"
        "}"
        "#carteCompte:hover {"
        "  border: 1px solid #4fc3f7;"
        "}"
    );

    return carte;
}

// ─── Slots de navigation ──────────────────────────────────────────────────────

void FenetreTableauBord::afficherDashboard() {
    stackedWidget->setCurrentWidget(pageDashboard);
    mettreAJourBoutonActif(btnDashboard);
    chargerComptes(); // rafraîchir à chaque visite
}

void FenetreTableauBord::afficherComptes() {
    stackedWidget->setCurrentWidget(pageComptes);
    mettreAJourBoutonActif(btnComptes);
}

void FenetreTableauBord::afficherOperations() {
    stackedWidget->setCurrentWidget(pageOperations);
    mettreAJourBoutonActif(btnOperations);
}

void FenetreTableauBord::afficherStatistiques() {
    stackedWidget->setCurrentWidget(pageStatistiques);
    mettreAJourBoutonActif(btnStatistiques);
}

void FenetreTableauBord::mettreAJourBoutonActif(QPushButton* boutonActif) {
    // Retirer la propriété "actif" de tous les boutons
    for (QPushButton* btn : {btnDashboard, btnComptes, btnOperations, btnStatistiques}) {
        btn->setProperty("actif", false);
        btn->style()->unpolish(btn);
        btn->style()->polish(btn);
    }
    // Marquer le bouton actif
    boutonActif->setProperty("actif", true);
    boutonActif->style()->unpolish(boutonActif);
    boutonActif->style()->polish(boutonActif);
}

void FenetreTableauBord::onDeconnexion() {
    authController->logout();
    // Rouvrir la fenêtre de connexion
    // On inclura FenetreConnexion ici à la prochaine étape pour éviter
    // l'inclusion circulaire — pour l'instant on ferme juste l'appli.
    close();
}

// ─── Export CSV ───────────────────────────────────────────────────────────────

void FenetreTableauBord::onExportCSV() {
    QString cheminFichier = QFileDialog::getSaveFileName(
        this, "Exporter le relevé", "releve.csv", "CSV (*.csv)");

    if (cheminFichier.isEmpty()) return;

    QFile fichier(cheminFichier);
    if (!fichier.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Erreur", "Impossible d'ouvrir le fichier.");
        return;
    }

    QTextStream flux(&fichier);
    // En-tête CSV
    flux << "Date,Type,Montant,Solde après,Description\n";

    for (int ligne = 0; ligne < tableTransactions->rowCount(); ++ligne) {
        for (int col = 0; col < tableTransactions->columnCount(); ++col) {
            if (col > 0) flux << ",";
            QString valeur = tableTransactions->item(ligne, col)
                             ? tableTransactions->item(ligne, col)->text() : "";
            // Échapper les virgules dans les valeurs
            if (valeur.contains(",")) valeur = "\"" + valeur + "\"";
            flux << valeur;
        }
        flux << "\n";
    }

    fichier.close();
    QMessageBox::information(this, "Export réussi",
        "Relevé exporté avec succès :\n" + cheminFichier);
}
