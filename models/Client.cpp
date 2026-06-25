#include "Client.h"

Client::Client(const QString& nom, const QString& prenom, const QString& email,
               const QString& adresse, const QString& telephone, const QString& passwordHash)
    : nom(nom), prenom(prenom), email(email), adresse(adresse),
      telephone(telephone), passwordHash(passwordHash)
{
}

void Client::ajouterCompte(const CompteBancaire& compte) {
    comptes.append(compte);
}

QVector<CompteBancaire>& Client::getComptes() {
    return comptes;
}

const QVector<CompteBancaire>& Client::getComptes() const {
    return comptes;
}
