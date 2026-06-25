#include "AuthController.h"
#include "../data/DataManager.h"
#include <QCryptographicHash>


AuthController* AuthController::getInstance()
    {
        static AuthController instance;
        return &instance;
    }

QString AuthController::hashPassword(const QString& mdpClair) {
    QByteArray hash = QCryptographicHash::hash(mdpClair.toUtf8(), QCryptographicHash::Sha256);
    return QString::fromLatin1(hash.toHex());
}

ResultatConnexion AuthController::login(const QString& email, const QString& mdpClair) {
    TryState& state = tryByEmail[email];  // cree une entree vide si absente

    // Compte actuellement verrouille ?
    if (state.blockedUntil.isValid() &&
        QDateTime::currentDateTime() < state.blockedUntil) {
        return ResultatConnexion::CompteVerrouille;
    }

    std::optional<Client> clientFound = DataManager::instance().getClientByEmail(email);
    QString hashSaisi = hashPassword(mdpClair);

    if (clientFound.has_value() && clientFound->getPasswordHash() == hashSaisi) {
        // Succes : on reinitialise le compteur d'echecs pour ce login.
        state.echecs = 0;
        state.blockedUntil = QDateTime();
        currentUser = clientFound;
        return ResultatConnexion::Succes;
    }

    // Echec : login inconnu OU mot de passe incorrect (meme reponse dans
    // les deux cas, volontairement, pour ne pas reveler si un login existe).
    state.echecs++;
    if (state.echecs >= ESSAIS_MAX) {
        state.blockedUntil = QDateTime::currentDateTime().addSecs(VERROUILLAGE_MINUTES * 60);
    }
    return ResultatConnexion::IdentifiantsInvalides;
}


bool AuthController::registerClient(const QString& nom, const QString& prenom, const QString& email,
    const QString& adresse, const QString& telephone, const QString& password){
    QString hashPassword = this->hashPassword(password);
    Client cl = Client(nom, prenom, email, adresse, telephone, hashPassword);
    return DataManager::instance().insertClient(cl);
};

void AuthController::logout() {
    currentUser.reset();
}