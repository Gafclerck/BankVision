#include "StatController.h"

StatController* StatController::getInstance() {
    static StatController unique;
    return &unique;
}

QVector<double> StatController::getSoldesMensuels(int idClient, int mois) {
    return DataManager::instance().getSoldesMensuels(idClient, mois);
}

QMap<CategorieTransaction, double> StatController::getRepartitionDepenses(int idClient) {
    return DataManager::instance().getRepartitionDepenses(idClient);
}

QPair<double, double> StatController::getRecettesDepenses(int idClient) {
    return DataManager::instance().getRecettesDepenses(idClient);
}

IndicateursCles StatController::getIndicateurs(int idClient) {
    return DataManager::instance().getIndicateurs(idClient);
}