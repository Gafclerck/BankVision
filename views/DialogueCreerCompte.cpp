#include "DialogueCreerCompte.h"
#include <QVBoxLayout>
#include <QHBoxLayout>

DialogueCreerCompte::DialogueCreerCompte(QWidget* parent)
    : QDialog(parent)
{
    construireInterface();
}

void DialogueCreerCompte::construireInterface() {
    setWindowTitle("Nouveau compte");
    setFixedSize(340, 200);

    QVBoxLayout* layout = new QVBoxLayout(this);
    layout->setSpacing(14);
    layout->setContentsMargins(24, 24, 24, 20);

    QLabel* titre = new QLabel("Type de compte", this);
    titre->setObjectName("sousTitre");
    layout->addWidget(titre);

    comboType = new QComboBox(this);
    comboType->addItem("Compte Courant",       static_cast<int>(TypeCompte::COURANT));
    comboType->addItem("Compte Épargne",        static_cast<int>(TypeCompte::EPARGNE));
    comboType->addItem("Compte Professionnel", static_cast<int>(TypeCompte::PROFESSIONNEL));
    layout->addWidget(comboType);

    labelErreur = new QLabel("", this);
    labelErreur->setObjectName("labelErreur");
    labelErreur->hide();
    layout->addWidget(labelErreur);

    layout->addStretch();

    QHBoxLayout* layoutBoutons = new QHBoxLayout();
    btnAnnuler  = new QPushButton("Annuler",  this);
    btnConfirmer = new QPushButton("Créer",   this);
    btnConfirmer->setObjectName("boutonPrimaire");
    layoutBoutons->addWidget(btnAnnuler);
    layoutBoutons->addWidget(btnConfirmer);
    layout->addLayout(layoutBoutons);

    connect(btnAnnuler,  &QPushButton::clicked, this, &QDialog::reject);
    connect(btnConfirmer, &QPushButton::clicked, this, &DialogueCreerCompte::onConfirmer);
}

TypeCompte DialogueCreerCompte::getTypeChoisi() const {
    return static_cast<TypeCompte>(comboType->currentData().toInt());
}

void DialogueCreerCompte::onConfirmer() {
    accept();
}
