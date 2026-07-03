#include "AdminController.h"
#include <QPrinter>
#include <QSqlQuery>
#include <QTextDocument>
#include <QDateTime>

AdminController* AdminController::getInstance() {
    static AdminController unique;
    return &unique;
}

QVector<Client> AdminController::getClients() {
    return DataManager::instance().getTousLesClients();
}

QVector<DemandePret> AdminController::getDemandesPretEnAttente() {
    return DataManager::instance().getDemandesPretEnAttente();
}

bool AdminController::validerDemande(int id) {
    return DataManager::instance().validerDemandePret(id);
}

bool AdminController::rejeterDemande(int id) {
    return DataManager::instance().rejeterDemandePret(id);
}

bool AdminController::genererRapportPDF(int idClient, int mois, int annee,
                                         const QString& cheminFichier) {
    // ── Récupérer les données nécessaires ──
    QVector<CompteBancaire> comptes =
        DataManager::instance().getComptesParClient(idClient);

    // Trouver le client parmi tous les clients
    QString nomClient = "Client #" + QString::number(idClient);
    for (const Client& c : DataManager::instance().getTousLesClients()) {
        if (c.getId() == idClient) {
            nomClient = c.getPrenom() + " " + c.getNom();
            break;
        }
    }

    IndicateursCles indicateurs = DataManager::instance().getIndicateursMois(idClient, mois, annee);
    auto [recettes, depenses] = DataManager::instance().getRecettesDepensesMois(idClient, mois, annee);
    // Noms de mois en français
    static const QStringList MOIS_FR = {
        "Janvier", "Février", "Mars", "Avril", "Mai", "Juin",
        "Juillet", "Août", "Septembre", "Octobre", "Novembre", "Décembre"
    };
    QString nomMois = (mois >= 1 && mois <= 12) ? MOIS_FR[mois - 1] : "?";

    // ── Construire le HTML du rapport ──
    // QTextDocument accepte un sous-ensemble de HTML/CSS — on reste simple
    QString html;
    html += "<html><body style='font-family: Arial, sans-serif; "
            "color: #1a2b4a; margin: 40px;'>";

    // En-tête
    html += "<h1 style='color: #1565c0; border-bottom: 2px solid #1565c0; "
            "padding-bottom: 10px;'>BankVision</h1>";
    html += QString("<h2>Relevé mensuel — %1 %2</h2>")
            .arg(nomMois).arg(annee);
    html += QString("<p><b>Client :</b> %1</p>").arg(nomClient);
    html += QString("<p><b>Généré le :</b> %1</p>")
            .arg(QDateTime::currentDateTime().toString("dd/MM/yyyy à HH:mm"));

    // Séparateur
    html += "<hr style='border: 1px solid #ccc; margin: 20px 0;'>";

    // Résumé des comptes avec solde à la fin du mois
    html += "<h3>Comptes</h3>";
    html += "<table width='100%' border='1' cellspacing='0' cellpadding='8' "
            "style='border-collapse: collapse; border-color: #ddd;'>";
    html += "<tr style='background-color: #e3f2fd;'>"
            "<th>IBAN</th><th>Type</th><th>Solde fin de mois</th></tr>";

    QString prefixe = QString("%1-%2").arg(annee).arg(mois, 2, 10, QChar('0'));

    for (const CompteBancaire& c : comptes) {
        QString typeStr;
        switch (c.getType()) {
            case TypeCompte::COURANT:       typeStr = "Courant";       break;
            case TypeCompte::EPARGNE:       typeStr = "Épargne";       break;
            case TypeCompte::PROFESSIONNEL: typeStr = "Professionnel"; break;
        }

        // Solde à la fin du mois = solde_apres de la dernière transaction du mois
        QSqlQuery qSolde(QSqlDatabase::database("bankvision"));
        qSolde.prepare(
            "SELECT solde_apres FROM transactions "
            "WHERE iban_compte = ? AND strftime('%Y-%m', date) = ? "
            "ORDER BY date DESC LIMIT 1"
        );
        qSolde.addBindValue(c.getIBAN());
        qSolde.addBindValue(prefixe);

        double soldeFin = c.getSolde(); // fallback : solde actuel si aucune transaction ce mois
        if (qSolde.exec() && qSolde.next())
            soldeFin = qSolde.value(0).toDouble();

        html += QString("<tr><td>%1</td><td>%2</td>"
                        "<td align='right'><b>%3 FCFA</b></td></tr>")
                .arg(c.getIBAN())
                .arg(typeStr)
                .arg(soldeFin, 0, 'f', 2);
    }
    html += "</table>";
    // Indicateurs
    html += "<h3 style='margin-top: 30px;'>Indicateurs clés</h3>";
    html += "<table width='100%' border='1' cellspacing='0' cellpadding='8' "
            "style='border-collapse: collapse; border-color: #ddd;'>";
    html += QString("<tr><td>Solde moyen</td>"
                    "<td align='right'><b>%1 FCFA</b></td></tr>")
            .arg(indicateurs.soldeMoyen, 0, 'f', 2);
    html += QString("<tr><td>Dépense maximale</td>"
                    "<td align='right'><b>%1 FCFA</b></td></tr>")
            .arg(indicateurs.depenseMax, 0, 'f', 2);
    html += QString("<tr><td>Total recettes</td>"
                    "<td align='right' style='color: green;'><b>%1 FCFA</b></td></tr>")
            .arg(recettes, 0, 'f', 2);
    html += QString("<tr><td>Total dépenses</td>"
                    "<td align='right' style='color: red;'><b>%1 FCFA</b></td></tr>")
            .arg(depenses, 0, 'f', 2);
    html += QString("<tr><td>Taux d'épargne</td>"
                    "<td align='right'><b>%1 %</b></td></tr>")
            .arg(indicateurs.tauxEpargne, 0, 'f', 1);
    html += "</table>";

    // Pied de page
    html += "<hr style='margin-top: 40px; border: 1px solid #ccc;'>";
    html += "<p style='color: #888; font-size: 11px; text-align: center;'>"
            "Document généré automatiquement par BankVision — "
            "Confidentiel</p>";
    html += "</body></html>";

    // ── Générer le PDF via QPrinter + QTextDocument ──
    QPrinter printer(QPrinter::HighResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(cheminFichier);
    printer.setPageSize(QPageSize(QPageSize::A4));
    printer.setPageMargins(QMarginsF(15, 15, 15, 15), QPageLayout::Millimeter);

    QTextDocument doc;
    doc.setHtml(html);
    // setPageSize synchronise la taille de page entre doc et printer
    doc.setPageSize(printer.pageRect(QPrinter::DevicePixel).size());
    doc.print(&printer);

    return true;
}

QVector<CompteBancaire> AdminController::getComptesClient(int idClient) {
    return DataManager::instance().getComptesParClient(idClient);
}