#include "PageOperations.h"
#include "../data/DataManager.h"
#include "../controllers/CompteController.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QMessageBox>
#include <QFrame>

PageOperations::PageOperations(AuthController* auth, QWidget* parent)
    : QWidget(parent), authController(auth)
{
    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setContentsMargins(30, 30, 30, 20);
    layout->setSpacing(16);

    QLabel* titre = new QLabel("Opérations Bancaires", this);
    titre->setObjectName("titrePage");
    layout->addWidget(titre);
    //layout->addWidget(pageComptes)
    onglets = new QTabWidget(this);
    onglets->setObjectName("onglets");
    onglets->addTab(construireOngletDepot(),    "  Dépôt  ");
    onglets->addTab(construireOngletRetrait(),  "  Retrait  ");
    onglets->addTab(construireOngletVirement(), "  Virement  ");
    onglets->addTab(construireOngletPret(),     "  Prêt  ");
    layout->addWidget(onglets);
}

// ─── Helpers ──────────────────────────────────────────────────────────────────

void PageOperations::remplirComboComptes(QComboBox* combo) {
    combo->clear();
    int idClient = authController->getCurrentUser().getId();
    QVector<CompteBancaire> comptes =
        CompteController::getInstance()->getComptes(idClient);

    for (const CompteBancaire& c : comptes) {
        QString typeStr;
        switch (c.getType()) {
            case TypeCompte::COURANT:       typeStr = "Courant";       break;
            case TypeCompte::EPARGNE:       typeStr = "Épargne";       break;
            case TypeCompte::PROFESSIONNEL: typeStr = "Professionnel"; break;
        }
        QString label = QString("%1 — %2 FCFA")
                        .arg(typeStr)
                        .arg(c.getSolde(), 0, 'f', 2);
        combo->addItem(label, c.getIBAN()); // userData = IBAN
    }
}

void PageOperations::afficherResultat(QLabel* label, const QString& msg, bool succes) {
    label->setText(msg);
    label->setObjectName(succes ? "labelSucces" : "labelErreur");
    // Forcer le rechargement du style QSS
    label->style()->unpolish(label);
    label->style()->polish(label);
    label->show();
}

void PageOperations::rafraichir() {
    remplirComboComptes(comboCompteDepot);
    remplirComboComptes(comboCompteRetrait);
    remplirComboComptes(comboCompteSource);
    remplirComboComptes(comboComptePret);
}

// ─── Construction des onglets ─────────────────────────────────────────────────

static QWidget* creerSeparateur() {
    QFrame* f = new QFrame();
    f->setFrameShape(QFrame::HLine);
    f->setObjectName("separateur");
    return f;
}

QWidget* PageOperations::construireOngletDepot() {
    QWidget* page = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(page);
    layout->setContentsMargins(30, 24, 30, 24);
    layout->setSpacing(14);

    QFormLayout* form = new QFormLayout();
    form->setSpacing(12);

    comboCompteDepot = new QComboBox(page);
    form->addRow("Compte :", comboCompteDepot);

    montantDepot = new QDoubleSpinBox(page);
    montantDepot->setMinimum(1);
    montantDepot->setMaximum(999999999);
    montantDepot->setSuffix(" FCFA");
    montantDepot->setDecimals(2);
    form->addRow("Montant :", montantDepot);

    descDepot = new QLineEdit(page);
    descDepot->setPlaceholderText("Optionnel");
    form->addRow("Description :", descDepot);

    layout->addLayout(form);
    layout->addWidget(creerSeparateur());

    btnDeposer = new QPushButton("Confirmer le dépôt", page);
    btnDeposer->setObjectName("boutonPrimaire");
    btnDeposer->setFixedHeight(40);
    layout->addWidget(btnDeposer);

    labelResultatDepot = new QLabel(page);
    labelResultatDepot->hide();
    layout->addWidget(labelResultatDepot);

    layout->addStretch();

    connect(btnDeposer, &QPushButton::clicked, this, &PageOperations::onDeposer);
    return page;
}

QWidget* PageOperations::construireOngletRetrait() {
    QWidget* page = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(page);
    layout->setContentsMargins(30, 24, 30, 24);
    layout->setSpacing(14);

    QFormLayout* form = new QFormLayout();
    form->setSpacing(12);

    comboCompteRetrait = new QComboBox(page);
    form->addRow("Compte :", comboCompteRetrait);

    montantRetrait = new QDoubleSpinBox(page);
    montantRetrait->setMinimum(1);
    montantRetrait->setMaximum(999999999);
    montantRetrait->setSuffix(" FCFA");
    montantRetrait->setDecimals(2);
    form->addRow("Montant :", montantRetrait);

    descRetrait = new QLineEdit(page);
    descRetrait->setPlaceholderText("Optionnel");
    form->addRow("Description :", descRetrait);
    // --- Catégorie (pour les statistiques) ---
    comboCategorie = new QComboBox(page);
    comboCategorie->addItem("Alimentation",  static_cast<int>(CategorieTransaction::ALIMENTATION));
    comboCategorie->addItem("Logement",      static_cast<int>(CategorieTransaction::LOGEMENT));
    comboCategorie->addItem("Transport",     static_cast<int>(CategorieTransaction::TRANSPORT));
    comboCategorie->addItem("Santé",         static_cast<int>(CategorieTransaction::SANTE));
    comboCategorie->addItem("Loisirs",       static_cast<int>(CategorieTransaction::LOISIRS));
    comboCategorie->addItem("Autre",         static_cast<int>(CategorieTransaction::AUTRE));
    form->addRow("Catégorie :", comboCategorie);
    layout->addLayout(form);
    layout->addWidget(creerSeparateur());

    btnRetirer = new QPushButton("Confirmer le retrait", page);
    btnRetirer->setObjectName("boutonPrimaire");
    btnRetirer->setFixedHeight(40);
    layout->addWidget(btnRetirer);

    labelResultatRetrait = new QLabel(page);
    labelResultatRetrait->hide();
    layout->addWidget(labelResultatRetrait);

    layout->addStretch();

    connect(btnRetirer, &QPushButton::clicked, this, &PageOperations::onRetirer);
    return page;
}

QWidget* PageOperations::construireOngletVirement() {
    QWidget* page = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(page);
    layout->setContentsMargins(30, 24, 30, 24);
    layout->setSpacing(14);

    QFormLayout* form = new QFormLayout();
    form->setSpacing(12);

    comboCompteSource = new QComboBox(page);
    form->addRow("Compte source :", comboCompteSource);

    champIbanDest = new QLineEdit(page);
    champIbanDest->setPlaceholderText("IBAN du compte destinataire");
    form->addRow("IBAN destinataire :", champIbanDest);

    montantVirement = new QDoubleSpinBox(page);
    montantVirement->setMinimum(1);
    montantVirement->setMaximum(999999999);
    montantVirement->setSuffix(" FCFA");
    montantVirement->setDecimals(2);
    form->addRow("Montant :", montantVirement);

    descVirement = new QLineEdit(page);
    descVirement->setPlaceholderText("Motif du virement");
    form->addRow("Description :", descVirement);

    layout->addLayout(form);
    layout->addWidget(creerSeparateur());

    btnVirer = new QPushButton("Confirmer le virement", page);
    btnVirer->setObjectName("boutonPrimaire");
    btnVirer->setFixedHeight(40);
    layout->addWidget(btnVirer);

    labelResultatVirement = new QLabel(page);
    labelResultatVirement->hide();
    layout->addWidget(labelResultatVirement);

    layout->addStretch();

    connect(btnVirer, &QPushButton::clicked, this, &PageOperations::onVirer);
    return page;
}

QWidget* PageOperations::construireOngletPret() {
    QWidget* page = new QWidget();
    QVBoxLayout* layout = new QVBoxLayout(page);
    layout->setContentsMargins(30, 24, 30, 24);
    layout->setSpacing(14);

    QFormLayout* form = new QFormLayout();
    form->setSpacing(12);

    montantPret = new QDoubleSpinBox(page);
    montantPret->setMinimum(10000);
    montantPret->setMaximum(999999999);
    montantPret->setSuffix(" FCFA");
    montantPret->setDecimals(0);
    form->addRow("Montant souhaité :", montantPret);

    tauxPret = new QDoubleSpinBox(page);
    tauxPret->setMinimum(0.1);
    tauxPret->setMaximum(30.0);
    tauxPret->setValue(5.0);
    tauxPret->setSuffix(" %");
    tauxPret->setDecimals(2);
    form->addRow("Taux annuel :", tauxPret);

    dureePret = new QSpinBox(page);
    dureePret->setMinimum(3);
    dureePret->setMaximum(360);
    dureePret->setValue(12);
    dureePret->setSuffix(" mois");
    form->addRow("Durée :", dureePret);

    comboComptePret = new QComboBox(page);
    form->addRow("Créditer sur :", comboComptePret);

    layout->addLayout(form);

    // Zone de simulation
    labelSimulation = new QLabel(page);
    labelSimulation->setObjectName("labelSucces");
    labelSimulation->setAlignment(Qt::AlignCenter);
    labelSimulation->hide();
    layout->addWidget(labelSimulation);

    layout->addWidget(creerSeparateur());

    QHBoxLayout* layoutBtns = new QHBoxLayout();
    btnSimuler = new QPushButton("Simuler", page);
    btnSimuler->setFixedHeight(40);

    btnDemanderPret = new QPushButton("Demander le prêt", page);
    btnDemanderPret->setObjectName("boutonPrimaire");
    btnDemanderPret->setFixedHeight(40);

    layoutBtns->addWidget(btnSimuler);
    layoutBtns->addWidget(btnDemanderPret);
    layout->addLayout(layoutBtns);

    layout->addStretch();

    connect(btnSimuler,     &QPushButton::clicked, this, &PageOperations::onSimulerPret);
    connect(btnDemanderPret, &QPushButton::clicked, this, &PageOperations::onDemanderPret);
    return page;
}

// ─── Slots ────────────────────────────────────────────────────────────────────

void PageOperations::onDeposer() {
    QString iban = comboCompteDepot->currentData().toString();
    double montant = montantDepot->value();
    QString desc = descDepot->text().trimmed();

    ResultatOperation res = OperationController::getInstance()->deposer(iban, montant, desc);

    switch (res) {
        case ResultatOperation::Succes:
            afficherResultat(labelResultatDepot,
                QString("✓ Dépôt de %1 FCFA effectué.").arg(montant, 0, 'f', 2), true);
            remplirComboComptes(comboCompteDepot);
            break;
        case ResultatOperation::MontantInvalide:
            afficherResultat(labelResultatDepot, "Montant invalide.", false); break;
        case ResultatOperation::CompteBloque:
            afficherResultat(labelResultatDepot, "Ce compte est bloqué.", false); break;
        default:
            afficherResultat(labelResultatDepot, "Erreur lors du dépôt.", false);
    }
}

void PageOperations::onRetirer() {
    QString iban      = comboCompteRetrait->currentData().toString();
    double  montant   = montantRetrait->value();
    QString desc      = descRetrait->text().trimmed();

    CategorieTransaction categorie = static_cast<CategorieTransaction>(
        comboCategorie->currentData().toInt()
    );

    ResultatOperation res = OperationController::getInstance()->retirer(
        iban, montant, desc, categorie   // categorie transmise ici
    );

    switch (res) {
        case ResultatOperation::Succes:
            afficherResultat(labelResultatRetrait,
                QString("✓ Retrait de %1 FCFA effectué.").arg(montant, 0, 'f', 2), true);
            remplirComboComptes(comboCompteRetrait);
            break;
        case ResultatOperation::SoldeInsuffisant:
            afficherResultat(labelResultatRetrait, "Solde insuffisant.", false); break;
        case ResultatOperation::MontantInvalide:
            afficherResultat(labelResultatRetrait, "Montant invalide.", false); break;
        case ResultatOperation::CompteBloque:
            afficherResultat(labelResultatRetrait, "Ce compte est bloqué.", false); break;
        default:
            afficherResultat(labelResultatRetrait, "Erreur lors du retrait.", false);
    }
}
void PageOperations::onVirer() {
    QString ibanSource = comboCompteSource->currentData().toString();
    QString ibanDest   = champIbanDest->text().trimmed();
    double  montant    = montantVirement->value();
    QString desc       = descVirement->text().trimmed();

    if (ibanDest.isEmpty()) {
        afficherResultat(labelResultatVirement, "IBAN destinataire requis.", false);
        return;
    }

    // ── Étape 1 : écran de confirmation ──
    int confirmation = QMessageBox::question(
        this,
        "Confirmer le virement",
        QString("Vous êtes sur le point d'effectuer un virement de\n\n"
                "   %1 FCFA\n\n"
                "vers le compte : %2\n\n"
                "Confirmez-vous cette opération ?")
            .arg(montant, 0, 'f', 2)
            .arg(ibanDest),
        QMessageBox::Yes | QMessageBox::No,
        QMessageBox::No  // bouton par défaut : Non — sécurité
    );

    // L'utilisateur a annulé → on ne fait rien
    if (confirmation != QMessageBox::Yes) return;

    // ── Étape 2 : exécution du virement ──
    ResultatOperation res = OperationController::getInstance()->virer(
        ibanSource, ibanDest, montant, desc);

    switch (res) {
        case ResultatOperation::Succes:
            afficherResultat(labelResultatVirement,
                QString("✓ Virement de %1 FCFA effectué.").arg(montant, 0, 'f', 2), true);
            champIbanDest->clear();
            remplirComboComptes(comboCompteSource);
            break;
        case ResultatOperation::SoldeInsuffisant:
            afficherResultat(labelResultatVirement, "Solde insuffisant.", false); break;
        case ResultatOperation::CompteIntrouvable:
            afficherResultat(labelResultatVirement, "IBAN destinataire introuvable.", false); break;
        case ResultatOperation::CompteBloque:
            afficherResultat(labelResultatVirement, "Compte bloqué.", false); break;
        default:
            afficherResultat(labelResultatVirement, "Erreur lors du virement.", false);
    }
}

void PageOperations::onSimulerPret() {
    double montant = montantPret->value();
    double taux    = tauxPret->value();
    int    duree   = dureePret->value();

    SimulationPret sim = OperationController::getInstance()->simulerPret(montant, taux, duree);

    labelSimulation->setText(
        QString("Mensualité : %1 FCFA  |  Coût total : %2 FCFA  |  Intérêts : %3 FCFA")
            .arg(sim.mensualite, 0, 'f', 2)
            .arg(sim.coutTotal,  0, 'f', 2)
            .arg(sim.coutTotal - montant, 0, 'f', 2)
    );
    labelSimulation->show();
}
void PageOperations::onDemanderPret() {
    onSimulerPret();  // afficher la simulation d'abord

    int rep = QMessageBox::question(this, "Confirmer la demande de prêt",
        QString("Voulez-vous soumettre une demande de prêt de %1 FCFA\n"
                "à %2% sur %3 mois ?\n\n"
                "⚠ La demande sera examinée par l'administration.")
            .arg(montantPret->value(), 0, 'f', 0)
            .arg(tauxPret->value())
            .arg(dureePret->value()),
        QMessageBox::Yes | QMessageBox::No);

    if (rep != QMessageBox::Yes) return;

    QString iban = comboComptePret->currentData().toString();
    ResultatOperation res = OperationController::getInstance()->demanderPret(
        iban, montantPret->value(), tauxPret->value(), dureePret->value());

    if (res == ResultatOperation::Succes) {
        // Message honnête : pas de crédit immédiat
        QMessageBox::information(this, "Demande soumise",
            "Votre demande de prêt a été soumise.\n"
            "Elle sera examinée par l'administration et\n"
            "le montant sera crédité après validation.");
    } else {
        QMessageBox::critical(this, "Erreur",
            "Impossible de soumettre la demande. Réessayez.");
    }
}