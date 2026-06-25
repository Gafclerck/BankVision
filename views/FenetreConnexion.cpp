#include "FenetreConnexion.h"
#include "FenetreTableauBord.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QApplication>
#include <QScreen>
#include <QDebug>

FenetreConnexion::FenetreConnexion(AuthController* controller, QWidget* parent)
    : QMainWindow(parent), authController(controller)
{
    // Ordre strict : d'abord construire les widgets, ensuite le style.
    // Inverser cet ordre causerait des bugs visuels (style appliqué sur
    // des widgets qui n'existent pas encore).
    construireInterface();
    appliquerStyle();

    // Centrer la fenêtre à l'écran
    QScreen* ecran = QApplication::primaryScreen();
    QRect geometrie = ecran->availableGeometry();
    move(geometrie.center() - rect().center());
}

void FenetreConnexion::construireInterface() {
    setWindowTitle("BankVision — Connexion");
    setMinimumSize(380, 480);
    resize(420, 500);

    // Widget central — Qt exige un widget central pour QMainWindow
    QWidget* widgetCentral = new QWidget(this);
    setCentralWidget(widgetCentral);

    // Layout principal : empile les éléments verticalement
    QVBoxLayout* layout = new QVBoxLayout(widgetCentral);
    layout->setSpacing(16);
    layout->setContentsMargins(50, 40, 50, 40);

    // --- Titre ---
    labelTitre = new QLabel("BankVision", this);
    labelTitre->setObjectName("labelTitre");
    labelTitre->setAlignment(Qt::AlignCenter);
    layout->addWidget(labelTitre);

    layout->addSpacing(20);

    // --- Champ Email ---
    labelEmail = new QLabel("Email", this);
    layout->addWidget(labelEmail);

    champEmail = new QLineEdit(this);
    champEmail->setPlaceholderText("votre@email.com");
    champEmail->setObjectName("champSaisie");
    layout->addWidget(champEmail);

    // --- Champ Mot de passe ---
    labelMotDePasse = new QLabel("Mot de passe", this);
    layout->addWidget(labelMotDePasse);

    champMotDePasse = new QLineEdit(this);
    champMotDePasse->setPlaceholderText("••••••••");
    champMotDePasse->setEchoMode(QLineEdit::Password); // masque la saisie
    champMotDePasse->setObjectName("champSaisie");
    layout->addWidget(champMotDePasse);

    // --- Label d'erreur (invisible par défaut) ---
    labelErreur = new QLabel("", this);
    labelErreur->setObjectName("labelErreur");
    labelErreur->setAlignment(Qt::AlignCenter);
    labelErreur->setWordWrap(true);
    labelErreur->hide();  // caché jusqu'à ce qu'il y ait une erreur
    layout->addWidget(labelErreur);

    // --- Animation de chargement ---
    labelAnimation = new QLabel(this);
    labelAnimation->setAlignment(Qt::AlignCenter);
    labelAnimation->hide();
    layout->addWidget(labelAnimation);

    // Tentative de chargement du GIF — si le fichier n'existe pas encore,
    // on continue sans crasher (l'animation est un bonus visuel, pas
    // une fonctionnalité critique).
    animationChargement = new QMovie(":/resources/images/loading.gif", QByteArray(), this);
    if (animationChargement->isValid()) {
        labelAnimation->setMovie(animationChargement);
    }

    layout->addStretch();  // pousse le bouton vers le bas

    // --- Bouton de connexion ---
    boutonConnexion = new QPushButton("Se connecter", this);
    boutonConnexion->setObjectName("boutonConnexion");
    boutonConnexion->setFixedHeight(45);
    layout->addWidget(boutonConnexion);

    // --- Connexions signaux → slots ---
    // Clic sur le bouton
    connect(boutonConnexion, &QPushButton::clicked,
            this, &FenetreConnexion::onBoutonConnexionClique);

    // Appui sur Entrée depuis le champ mot de passe (UX : évite d'avoir
    // à cliquer le bouton avec la souris)
    connect(champMotDePasse, &QLineEdit::returnPressed,
            this, &FenetreConnexion::onBoutonConnexionClique);
}

void FenetreConnexion::appliquerStyle() {
    // Fond bleu nuit demandé par le cahier des charges (section 6.2.1)
    setStyleSheet(R"(
        QMainWindow, QWidget {
            background-color: #0d1b2a;
        }
        QLabel {
            color: #e0e0e0;
            font-size: 14px;
        }
        #labelTitre {
            color: #4fc3f7;
            font-size: 28px;
            font-weight: bold;
            letter-spacing: 2px;
        }
        #champSaisie {
            background-color: #1b2a3b;
            color: #e0e0e0;
            border: 1px solid #4fc3f7;
            border-radius: 8px;
            padding: 10px;
            font-size: 14px;
        }
        #champSaisie:focus {
            border: 2px solid #4fc3f7;
        }
        #boutonConnexion {
            background-color: #4fc3f7;
            color: #0d1b2a;
            border: none;
            border-radius: 8px;
            font-size: 15px;
            font-weight: bold;
        }
        #boutonConnexion:hover {
            background-color: #81d4fa;
        }
        #boutonConnexion:pressed {
            background-color: #0288d1;
        }
        #labelErreur {
            color: #ef5350;
            font-size: 13px;
        }
    )");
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
    // 1. Récupérer les valeurs saisies et les nettoyer
    QString email    = champEmail->text().trimmed();
    QString password = champMotDePasse->text();

    // 2. Validation côté Vue : champs vides (évite un aller-retour inutile
    //    vers le Controller pour quelque chose qu'on peut détecter ici)
    if (email.isEmpty() || password.isEmpty()) {
        afficherErreur("Veuillez remplir tous les champs.");
        return;
    }

    // 3. Cacher le message d'erreur précédent et montrer l'animation
    labelErreur->hide();
    afficherAnimation(true);
    boutonConnexion->setEnabled(false);  // évite les double-clics pendant le traitement

    // 4. Déléguer la logique au Controller — la Vue ne vérifie RIEN d'autre
    ResultatConnexion resultat = authController->login(email, password);

    // 5. Traiter le résultat retourné par le Controller
    afficherAnimation(false);
    boutonConnexion->setEnabled(true);

    switch (resultat) {
        case ResultatConnexion::Succes: {
            FenetreTableauBord* tableau = new FenetreTableauBord(authController);
            tableau->show();
            this->close();
            break;
        }

        case ResultatConnexion::IdentifiantsInvalides:
            afficherErreur("Email ou mot de passe incorrect.");
            champMotDePasse->clear();  // effacer le mot de passe mal saisi
            champMotDePasse->setFocus();
            break;

        case ResultatConnexion::CompteVerrouille:
            afficherErreur("Compte temporairement verrouillé.\nRéessayez dans 5 minutes.");
            boutonConnexion->setEnabled(false);
            break;
    }
}
