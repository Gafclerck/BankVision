#include "CompteBancaire.h"
#include <algorithm>

CompteBancaire::CompteBancaire(const QString& iban, TypeCompte type, double soldeInitial)
    : iban(iban), solde(soldeInitial), type(type), statut(StatutCompte::ACTIF)
{
}


QVector<Transaction> CompteBancaire::getHistorique(int n) const {
    int debut = historique.size() > n ? (int)(historique.size() - n) : 0;
    return historique.mid(debut);
}
