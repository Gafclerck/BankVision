#pragma once
#include <QString>
#include <optional>
#include "../models/CompteBancaire.h" 

enum class ResultatOperation {
    Succes,
    SoldeInsuffisant,
    MontantInvalide,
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

    // categorie optionnelle avec valeur par défaut AUTRE :
    // le code existant qui appelle retirer() sans catégorie compile sans modification
    ResultatOperation retirer(const QString& iban, double montant,
                              const QString& description = "",
                              CategorieTransaction categorie = CategorieTransaction::AUTRE);

    // virement_sortant est une dépense → catégorisable
    // virement_entrant garde toujours AUTRE (recette, pas une dépense)
    ResultatOperation virer(const QString& ibanSource,
                            const QString& ibanDest,
                            double montant,
                            const QString& description = "",
                            CategorieTransaction categorie = CategorieTransaction::AUTRE);

    SimulationPret    simulerPret(double montant, double tauxAnnuel, int dureeMois);
    ResultatOperation demanderPret(const QString& iban, double montant,
                                   double tauxAnnuel, int dureeMois);

private:
    OperationController() = default;

    std::optional<CompteBancaire> getCompte(const QString& iban);

    // categorie ajoutée — transmise directement à t.categorie avant insertTransaction
    bool persisterOperation(const QString& iban, const QString& type,
                            double montant, double soldeApres,
                            const QString& description,
                            CategorieTransaction categorie = CategorieTransaction::AUTRE);
};