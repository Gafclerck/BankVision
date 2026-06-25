#include <QApplication>
#include <QDir>
#include <QDebug>
#include "data/DataManager.h"
#include "controllers/AuthController.h"
#include "views/FenetreConnexion.h"

int main(int argc, char* argv[]) {
    qputenv("QT_QPA_PLATFORM", "xcb");
    QApplication app(argc, argv);

    QDir().mkpath("data");

    if (!DataManager::instance().initialiser("data/banque.db")) {
        qCritical() << "Impossible d'ouvrir la base de données. Arrêt.";
        return 1;
    }

    AuthController* ctrl = AuthController::getInstance();
    //ctrl->registerClient("AMADOU", "Gafar", "clerck@gmail.com", "mz-01", "+221 78 521 27 58","pass");
    FenetreConnexion fenetre(ctrl);
    fenetre.show();

    return app.exec();
}
