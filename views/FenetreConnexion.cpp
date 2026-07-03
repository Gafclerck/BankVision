#include "FenetreConnexion.h"
#include "FenetreTableauBord.h"
#include "FenetreAdmin.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QApplication>
#include <QScreen>
#include <QDebug>

FenetreConnexion::FenetreConnexion(AuthController* controller, QWidget* parent)
    : QMainWindow(parent), authController(controller)
{
    construireInterface();

    QScreen* ecran = QApplication::primaryScreen();
    QRect geometrie = ecran->availableGeometry();
    move(geometrie.center() - rect().center());
}

void FenetreConnexion::construireInterface() {
    setWindowTitle("BankVision — Connexion");
    setMinimumSize(480, 560);
    resize(520, 600);

    // ── Niveau 1 : widget central avec fond sombre ──
    // On lui donne un objectName pour pouvoir le cibler en QSS
    QWidget* widgetCentral = new QWidget(this);
    widgetCentral->setObjectName("fondConnexion");
    widgetCentral->setStyleSheet(
        "#fondConnexion { background-color: #070f1a; }"
    );
    setCentralWidget(widgetCentral);

    // Layout centrant : pousse le panneau au centre horizontalement et verticalement
    QVBoxLayout* layoutCentral = new QVBoxLayout(widgetCentral);
    layoutCentral->setAlignment(Qt::AlignCenter);
    layoutCentral->setContentsMargins(0, 0, 0, 0);

    // ── Niveau 2 : panneau (la "carte" de connexion) ──
    QWidget* panneau = new QWidget(widgetCentral);
    panneau->setFixedWidth(400);
    // border-radius fonctionne sur QWidget uniquement si background-color est défini
    panneau->setStyleSheet(
        "QWidget {"
        "  background-color: #0d1b2a;"
        "  border: 1.5px solid #1e3554;"
        "  border-radius: 18px;"
        "}"
        // Les enfants héritent du background — il faut les remettre à transparent
        // pour qu'ils ne dessinent pas un rectangle blanc par-dessus le panneau
        "QLabel { background: transparent; border: none; }"
        "QLineEdit {"
        "  background-color: #0a1628;"
        "  border: 1.5px solid #1e3554;"
        "  border-radius: 10px;"
        "  color: #e8edf2;"
        "  padding: 11px 14px;"
        "  font-size: 14px;"
        "}"
        "QLineEdit:focus { border-color: #4fc3f7; background-color: #0f1e30; }"
        "QPushButton#boutonConnexion {"
        "  background: qlineargradient(x1:0,y1:0,x2:0,y2:1,"
        "    stop:0 #1e88e5, stop:1 #1565c0);"
        "  color: white;"
        "  border: none;"
        "  border-radius: 10px;"
        "  font-size: 15px;"
        "  font-weight: 700;"
        "  padding: 12px;"
        "}"
        "QPushButton#boutonConnexion:hover {"
        "  background: qlineargradient(x1:0,y1:0,x2:0,y2:1,"
        "    stop:0 #42a5f5, stop:1 #1976d2);"
        "}"
        "QPushButton#boutonConnexion:disabled {"
        "  background: #1a2e48;"
        "  color: #3a5570;"
        "}"
    );

    layoutCentral->addWidget(panneau);

    // ── Layout interne du panneau ──
    QVBoxLayout* layoutPanneau = new QVBoxLayout(panneau);
    layoutPanneau->setSpacing(14);
    layoutPanneau->setContentsMargins(40, 40, 40, 40);

    // ── Logo ──
    // "Bank" en blanc + "Vision" en bleu accent — différenciation visuelle
    labelTitre = new QLabel(panneau);
    labelTitre->setObjectName("labelTitre");
    labelTitre->setText(
        "<span style='color:#e8edf2; font-size:30px; font-weight:800;'>Bank</span>"
        "<span style='color:#4fc3f7; font-size:30px; font-weight:800;'>Vision</span>"
    );
    labelTitre->setAlignment(Qt::AlignCenter);
    layoutPanneau->addWidget(labelTitre);

    // Sous-titre discret
    QLabel* labelSousTitre = new QLabel("Connectez-vous à votre espace", panneau);
    labelSousTitre->setAlignment(Qt::AlignCenter);
    labelSousTitre->setStyleSheet("color: #4a7090; font-size: 13px; border:none;");
    layoutPanneau->addWidget(labelSousTitre);

    layoutPanneau->addSpacing(10);

    // ── Séparateur ──
    QFrame* sep = new QFrame(panneau);
    sep->setFrameShape(QFrame::HLine);
    sep->setStyleSheet("background-color: #1a2e48; border: none; max-height: 1px;");
    layoutPanneau->addWidget(sep);

    layoutPanneau->addSpacing(6);

    // ── Champ Email ──
    labelEmail = new QLabel("Email", panneau);
    labelEmail->setStyleSheet(
        "color: #6a8aaa; font-size: 12px; font-weight: 600;"
        "letter-spacing: 0.5px; border: none;"
    );
    layoutPanneau->addWidget(labelEmail);

    champEmail = new QLineEdit(panneau);
    champEmail->setPlaceholderText("votre@email.com");
    champEmail->setFixedHeight(44);
    layoutPanneau->addWidget(champEmail);

    // ── Champ Mot de passe ──
    labelMotDePasse = new QLabel("Mot de passe", panneau);
    labelMotDePasse->setStyleSheet(
        "color: #6a8aaa; font-size: 12px; font-weight: 600;"
        "letter-spacing: 0.5px; border: none;"
    );
    layoutPanneau->addWidget(labelMotDePasse);

    champMotDePasse = new QLineEdit(panneau);
    champMotDePasse->setPlaceholderText("••••••••");
    champMotDePasse->setEchoMode(QLineEdit::Password);
    champMotDePasse->setFixedHeight(44);
    layoutPanneau->addWidget(champMotDePasse);

    // ── Label erreur ──
    labelErreur = new QLabel("", panneau);
    labelErreur->setObjectName("labelErreur");
    labelErreur->setAlignment(Qt::AlignCenter);
    labelErreur->setWordWrap(true);
    labelErreur->setStyleSheet(
        "color: #ef5350; font-size: 13px; background-color: #1e0a0a;"
        "border: 1.5px solid #4a1515; border-radius: 8px; padding: 8px 12px;"
    );
    labelErreur->hide();
    layoutPanneau->addWidget(labelErreur);

    // ── Animation chargement ──
    labelAnimation = new QLabel(panneau);
    labelAnimation->setAlignment(Qt::AlignCenter);
    labelAnimation->hide();
    layoutPanneau->addWidget(labelAnimation);

    animationChargement = new QMovie(
        ":/resources/images/loading.gif", QByteArray(), this
    );
    if (animationChargement->isValid())
        labelAnimation->setMovie(animationChargement);

    layoutPanneau->addSpacing(6);

    // ── Bouton Se connecter ──
    boutonConnexion = new QPushButton("Se connecter", panneau);
    boutonConnexion->setObjectName("boutonConnexion");
    boutonConnexion->setFixedHeight(46);
    boutonConnexion->setCursor(Qt::PointingHandCursor);
    layoutPanneau->addWidget(boutonConnexion);

    // ── Signaux ──
    connect(boutonConnexion, &QPushButton::clicked,
            this, &FenetreConnexion::onBoutonConnexionClique);
    connect(champMotDePasse, &QLineEdit::returnPressed,
            this, &FenetreConnexion::onBoutonConnexionClique);
}

void FenetreConnexion::afficherErreur(const QString& message) {
    labelErreur->setText(message);
    labelErreur->show();
}

void FenetreConnexion::afficherAnimation(bool visible) {
    if (!animationChargement->isValid()) return;
    if (visible) {
        labelAnimation->show();
        animationChargement->start();
    } else {
        animationChargement->stop();
        labelAnimation->hide();
    }
}

void FenetreConnexion::onBoutonConnexionClique() {
    QString email    = champEmail->text().trimmed();
    QString password = champMotDePasse->text();

    if (email.isEmpty() || password.isEmpty()) {
        afficherErreur("Veuillez remplir tous les champs.");
        return;
    }

    labelErreur->hide();
    afficherAnimation(true);
    boutonConnexion->setEnabled(false);

    ResultatConnexion resultat = authController->login(email, password);

    afficherAnimation(false);
    boutonConnexion->setEnabled(true);

    switch (resultat) {
        case ResultatConnexion::Succes: {
            if (authController->getCurrentUser().getIsAdmin()) {
                // Compte admin → ouvrir le backoffice
                FenetreAdmin* admin = new FenetreAdmin(authController);
                admin->show();
            } else {
                // Compte client normal → ouvrir le tableau de bord
                FenetreTableauBord* tableau = new FenetreTableauBord(authController);
                tableau->show();
            }
            this->close();
            break;
        }
        case ResultatConnexion::IdentifiantsInvalides:
            afficherErreur("Email ou mot de passe incorrect.");
            champMotDePasse->clear();
            champMotDePasse->setFocus();
            break;
        case ResultatConnexion::CompteVerrouille:
            afficherErreur("Compte temporairement verrouillé.\nRéessayez dans 5 minutes.");
            boutonConnexion->setEnabled(false);
            break;
    }
}