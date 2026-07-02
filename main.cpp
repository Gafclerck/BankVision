#include <QApplication>
#include <iostream>
#include <QDir>
#include <QFile>
#include <QDebug>
#include "data/DataManager.h"
#include "controllers/AuthController.h"
#include "views/FenetreConnexion.h"

int main(int argc, char* argv[]) {
    qputenv("QT_QPA_PLATFORM", "xcb");
    QApplication app(argc, argv);

    // Chargement du style global — une seule fois pour toute l'application
    QFile styleFile(":/resources/styles/style.qss");
    if (styleFile.open(QIODevice::ReadOnly)) {
        app.setStyleSheet(styleFile.readAll());
    } else {
        qWarning() << "Impossible de charger le fichier de style.";
    }

    QDir().mkpath("data");

    if (!DataManager::instance().initialiser("/home/clerck/BankVision/data/banque.db")) {
        qCritical() << "Impossible d'ouvrir la base de données. Arrêt.";
        return 1;
    }

    AuthController* ctrl = AuthController::getInstance();
    try{
        ctrl->registerClient("AMADOU", "gafar", "clerck@gmail.com", "MZ-O1", "+221 34 34 5", "pass");
    }
    catch (int){
        std::cout << "Insertion echoué ou gafar deja existant" << std::endl;
    }
    FenetreConnexion fenetre(ctrl);
    fenetre.show();

    return app.exec();
}
