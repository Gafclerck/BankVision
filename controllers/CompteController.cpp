#include "CompteController.h"
#include "../data/DataManager.h"
#include <QDateTime>
#include <QRandomGenerator>

CompteController* CompteController::getInstance() {
    static CompteController unique;
    return &unique;
}

QString CompteController::genererIBAN() {
    // Format : SN + timestamp ms + 4 chiffres aléatoires
    // Suffisant pour un projet académique — pas conforme ISO 13616
    qint64 ts = QDateTime::currentMSecsSinceEpoch();
    int rand4 = QRandomGenerator::global()->bounded(1000, 9999);
    return QString("SN%1%2").arg(ts).arg(rand4);
}

ResultatCompte CompteController::creerCompte(const Client& client, TypeCompte type) {
    QVector<CompteBancaire> existants = DataManager::instance().getComptesParClient(client.getId());

    // Limite : 3 comptes max par client
    if (existants.size() >= 3)
        return ResultatCompte::LimiteAtteinte;

    // Un seul compte de chaque type
    for (const CompteBancaire& c : existants) {
        if (c.getType() == type)
            return ResultatCompte::TypeDejaExistant;
    }

    CompteBancaire nouveau(genererIBAN(), type, 0.0);
    nouveau.setIdClient(client.getId());

    if (!DataManager::instance().insertCompte(nouveau, client.getId()))
        return ResultatCompte::ErreurBase;

    return ResultatCompte::Succes;
}

QVector<CompteBancaire> CompteController::getComptes(int idClient) {
    return DataManager::instance().getComptesParClient(idClient);
}
