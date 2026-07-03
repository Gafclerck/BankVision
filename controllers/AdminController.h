#pragma once
#include <QString>
#include <QVector>
#include "../models/Client.h"
#include "../data/DataManager.h"  // DemandePret + IndicateursCles
#include "../models/CompteBancaire.h"


class AdminController {
public:
    static AdminController* getInstance();

    // Délégation pure vers DataManager
    QVector<Client>      getClients();
    QVector<DemandePret> getDemandesPretEnAttente();
    bool                 validerDemande(int id);
    bool                 rejeterDemande(int id);
    QVector<CompteBancaire> getComptesClient(int idClient);
    // Génère un rapport PDF mensuel pour un client donné
    // Retourne true si le fichier a été créé avec succès
    bool genererRapportPDF(int idClient, int mois, int annee,
                           const QString& cheminFichier);

private:
    AdminController() = default;
};