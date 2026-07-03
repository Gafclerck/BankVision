#include <QApplication>
#include <iostream>
#include <QDir>
#include <QFile>
#include <QDebug>
#include <QSqlQuery>
#include <QSqlDatabase>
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
    // Seed compte de test client (échoue silencieusement si déjà existant)
    ctrl->registerClient("AMADOU", "gafar", "clerck@gmail.com","MZ-O1", "+221 34 34 5", "pass");

    // Seed compte admin — créé directement via DataManager
    // car registerClient() ne gère pas is_admin
    {
        QSqlQuery q(QSqlDatabase::database("bankvision"));
        q.prepare("INSERT OR IGNORE INTO clients "
                "(nom, prenom, email, adresse, telephone, mdp_hash, is_admin) "
                "VALUES (?, ?, ?, ?, ?, ?, 1)");
        q.addBindValue("Admin");
        q.addBindValue("BankVision");
        q.addBindValue("admin@gmail.com");
        q.addBindValue("Siège social");
        q.addBindValue("+221 0 0");
        q.addBindValue(AuthController::hashPassword("pass"));
        q.exec();
    }
    
    FenetreConnexion fenetre(ctrl);
    fenetre.show();

    return app.exec();
}
