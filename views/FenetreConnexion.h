#pragma once
#include <QMainWindow>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QMovie>
#include "../controllers/AuthController.h"

// Vue de connexion — responsabilités strictement limitées à :
//   1. Afficher les champs email / mot de passe
//   2. Appeler AuthController::login() sur clic du bouton
//   3. Afficher le résultat (succès, échec, verrouillage)
//   4. Ouvrir FenetreTableauBord en cas de succès
//
// Ce qu'elle ne fait PAS : logique métier, accès base de données,
// comptage des essais — tout ça appartient à AuthController.
class FenetreConnexion : public QMainWindow {
    Q_OBJECT  // obligatoire pour utiliser les signaux et slots Qt

public:
    // Le controller est injecté en paramètre : la Vue ne le crée pas
    // elle-même. Cela respecte le principe MVC (la Vue ne dépend pas
    // de l'implémentation concrète du Controller) et facilite les tests.
    explicit FenetreConnexion(AuthController* controller, QWidget* parent = nullptr);

private slots:
    // Slot : méthode déclenchée automatiquement quand le bouton est cliqué
    // ou quand l'utilisateur appuie sur Entrée dans un champ.
    void onBoutonConnexionClique();

private:
    // --- Widgets de l'interface ---
    QLabel*      labelTitre;
    QLabel*      labelEmail;
    QLineEdit*   champEmail;
    QLabel*      labelMotDePasse;
    QLineEdit*   champMotDePasse;
    QPushButton* boutonConnexion;
    QLabel*      labelErreur;     // affiche les messages d'erreur
    QLabel*      labelAnimation;  // contiendra l'animation de chargement
    QMovie*      animationChargement;

    // --- Référence vers le Controller (injectée, jamais possédée par la Vue) ---
    AuthController* authController;

    // --- Méthodes privées de construction de l'interface ---
    void construireInterface();
    void appliquerStyle();
    void afficherErreur(const QString& message);
    void afficherAnimation(bool visible);
};
