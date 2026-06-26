#pragma once
#include <QDialog>
#include <QComboBox>
#include <QPushButton>
#include <QLabel>
#include "../models/CompteBancaire.h"

class DialogueCreerCompte : public QDialog {
    Q_OBJECT

public:
    explicit DialogueCreerCompte(QWidget* parent = nullptr);
    TypeCompte getTypeChoisi() const;

private slots:
    void onConfirmer();

private:
    QComboBox*   comboType;
    QPushButton* btnConfirmer;
    QPushButton* btnAnnuler;
    QLabel*      labelErreur;

    void construireInterface();
};
