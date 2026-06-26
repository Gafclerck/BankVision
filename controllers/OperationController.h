#pragma once
#include <QString>
#include "../models/CompteBancaire.h"

enum class ResultatOperation {
    Succes,
    SoldeInsuffisant,
    MontantInvalide,      // montant <= 0
    CompteIntrouvable,
    CompteBloque,
    ErreurBase
};

struct SimulationPret {
    double montant;
    double tauxAnnuel;
    int    dureesMois;
    double mensualite;
    double coutTotal;
};

class OperationController {
public:
    static OperationController* getInstance();

    ResultatOperation deposer(const QString& iban, double montant,
                              const QString& description = "");

    ResultatOperation retirer(const QString& iban, double montant,
                              const QString& description = "");

    ResultatOperation virer(const QString& ibanSource,
                            const QString& ibanDest,
                            double montant,
                            const QString& description = "");

    SimulationPret simulerPret(double montant, double tauxAnnuel, int dureeMois);
    ResultatOperation demanderPret(const QString& iban, double montant,
                                   double tauxAnnuel, int dureeMois);

private:
    OperationController() = default;

    // Helpers internes
    std::optional<CompteBancaire> getCompte(const QString& iban);
    bool persisterOperation(const QString& iban, const QString& type,
                            double montant, double soldeApres,
                            const QString& description);
};
