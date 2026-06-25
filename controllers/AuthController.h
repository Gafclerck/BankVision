#pragma once
#include <QString>
#include <QMap>
#include <QDateTime>
#include <optional>
#include "../models/Client.h"

// Résultat d'une tentative de connexion. Permet à la Vue d'afficher un
// message précis sans connaître les détails de la logique de vérification
// (c'est tout l'intérêt de séparer Controller et View).
enum class ResultatConnexion { Succes, IdentifiantsInvalides, CompteVerrouille };

class AuthController {
public:
    static const int ESSAIS_MAX = 3;
    static const int VERROUILLAGE_MINUTES = 5;

    static AuthController* getInstance();
    ResultatConnexion login(const QString& login, const QString& mdpClair);
    void logout();
    bool isConnected() const { return currentUser.has_value(); }
    bool registerClient(const QString& nom, const QString& prenom, const QString& email,
                        const QString& adresse, const QString& telephone, const QString& password
                    );
    // Ne pas appeler si estConnecte() est faux.
    const Client& getCurrentUser() const { return *currentUser; }

    // Public et statique : sera réutilisé à l'étape Gestion des Comptes
    // pour hasher le mot de passe au moment de créer un client.
    static QString hashPassword(const QString& mdpClair);

private:
    AuthController() = default;
    ~AuthController() = default;
    struct TryState {
        int echecs = 0;
        QDateTime blockedUntil;
    };

    QMap<QString, TryState> tryByEmail;
    // std::optional plutot qu'un Client* : pas de new/delete a gerer,
    // donc pas de fuite memoire possible sur cette variable.
    std::optional<Client> currentUser;
};
