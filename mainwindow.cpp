#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "xlsxdocument.h"
#include "etudiant.h"
#include <QStandardItemModel>
#include <QSortFilterProxyModel>
#include <QHeaderView>
#include <QDebug>
#include <QFile>
#include <QDir>
#include <QString>
#include <QMenu>
#include <QAction>
#include <QMessageBox>
#include <QDialog>
#include <QFormLayout>
#include <QDialogButtonBox>
#include <QCursor>
#include <QCloseEvent>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::Etudiants)
{
    ui->setupUi(this);
    centralWidget()->setWindowTitle("Inscription");
    ui->searchbar->setPlaceholderText("Rechercher par nom ou prenom ou niveau ou mention");
    ui->name_edit->setPlaceholderText("Nom");
    ui->prenom_edit->setPlaceholderText("Prenom");
    ui->niveau_edit->addItems({"L2", "L1", "L3", "M1", "M2"});
    ui->mention_edit->addItems({"MIT", "SVT", "MI", "Physique", "Chimie", "Mathématiques"});
    init_page = 0;

    // 1. Créer le modèle
    my_model = new QStandardItemModel(this);
    my_model->setHorizontalHeaderLabels({"Nom", "Prenom", "Niveau", "Mention"});

    // 2. Créer et configurer le proxy
    proxyModel = new QSortFilterProxyModel(this);
    proxyModel->setSourceModel(my_model);
    proxyModel->setFilterKeyColumn(-1);
    proxyModel->setFilterCaseSensitivity(Qt::CaseInsensitive);

    // 3. Lier le proxy au tableau
    ui->tableView->setModel(proxyModel);
    ui->tableView->setSortingEnabled(true);

    // 4. Réglages visuels
    ui->tableView->verticalHeader()->setVisible(false);
    ui->tableView->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    ui->tableView->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Fixed);
    ui->tableView->setColumnWidth(2, 70);
    ui->tableView->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Fixed);
    ui->tableView->setColumnWidth(3, 150);

    // 5. Connection
    connect(ui->searchbar, &QLineEdit::textChanged, this, [this](const QString& texte){
        proxyModel->setFilterFixedString(texte);

        bool rechercheon = !texte.isEmpty();

        if(rechercheon)
        {
            fill_Modele_complet();
        }
        else
        {
            fill_Modele();
        }
    });
    connect(ui->tableView, &QTableView::clicked, this, &MainWindow::screen_menu);
    connect(ui->add_btn,&QPushButton::clicked,this, &MainWindow::adding_etudiant);
    connect(ui->btn_prev, &QPushButton::clicked, this, [this](){
        init_page--;
        fill_Modele();
    });

    connect(ui->btn_next, &QPushButton::clicked, this, [this](){
        init_page++;
        fill_Modele();
    });

    if (QFile::exists("liste_etudiants.xlsx")) {
        exel = new QXlsx::Document("liste_etudiants.xlsx");
    }
    else
        exel = new QXlsx::Document(this);

    obtain_list();
    fill_Modele();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::closeEvent(QCloseEvent* event)
{
    QMessageBox::StandardButton reponse = QMessageBox::question(
        this,
        "Sauvegarde",
        "Voulez-vous sauvegarder les modifications avant de quitter ?",
        QMessageBox::Yes | QMessageBox::No | QMessageBox::Cancel
        );

    if (reponse == QMessageBox::Yes) {
        if (QFile::exists("liste_etudiants.xlsx")) {
            exel->save();
        } else {
            exel->saveAs("liste_etudiants.xlsx");
        }
        event->accept();
    }
    else if (reponse == QMessageBox::No) {
        event->accept();
    }
    else {
        event->ignore();
    }

}
void MainWindow::adding_etudiant()
{
    Etudiant init;
    init.m_nom = ui->name_edit->text().toUpper();
    init.m_prenom = ui->prenom_edit->text();
    init.m_niveau = ui->niveau_edit->currentText();
    init.m_mention = ui->mention_edit->currentText();

    if(init.m_nom.isEmpty() || init.m_prenom.isEmpty())
    {
        QMessageBox::warning(this, "Erreur", "Tous les champs sont obligatoires !");
        return;
    }
    ui->name_edit->clear();
    ui->prenom_edit->clear();
    add_etudiant(init);
}

void MainWindow::add_etudiant(Etudiant init)
{
    if(!exel->read(1,1).isValid())
    {
    exel->write(1, 1, "Nom");
    exel->write(1, 2, "Prenom");
    exel->write(1, 3, "Niveau");
    exel->write(1, 4, "Mention");    
    }

    int new_row = list_etudiants.size() + 2;
    exel->write(new_row, 1, init.m_nom);
    exel->write(new_row, 2, init.m_prenom);
    exel->write(new_row, 3, init.m_niveau);
    exel->write(new_row, 4, init.m_mention);
    list_etudiants.append(init);

    fill_Modele();

}

void MainWindow::obtain_list()
{
    list_etudiants.clear();
    Etudiant init;

    int row = 2;
    while (exel->read(row, 1).isValid()) {
        QString nom     = exel->read(row, 1).toString();
        QString prenom  = exel->read(row, 2).toString();
        QString niveau  = exel->read(row, 3).toString();
        QString mention = exel->read(row, 4).toString();
        init.m_nom =nom;
        init.m_prenom = prenom;
        init.m_niveau = niveau;
        init.m_mention = mention;
        list_etudiants.append(init);
        row++;
    }

}
void MainWindow::fill_Modele_complet()
{
    my_model->removeRows(0, my_model->rowCount());
    for (const Etudiant& e : list_etudiants) {
        QList<QStandardItem*> ligne;
        QStandardItem* nom     = new QStandardItem(e.m_nom);
        QStandardItem* prenom  = new QStandardItem(e.m_prenom);
        QStandardItem* niveau  = new QStandardItem(e.m_niveau);
        QStandardItem* mention = new QStandardItem(e.m_mention);
        nom->setTextAlignment(Qt::AlignCenter);
        prenom->setTextAlignment(Qt::AlignCenter);
        niveau->setTextAlignment(Qt::AlignCenter);
        mention->setTextAlignment(Qt::AlignCenter);
        ligne << nom << prenom << niveau << mention;
        my_model->appendRow(ligne);
    }
}
void MainWindow::fill_Modele()
{
    total_page = (list_etudiants.size() + nb_etudiant -1)/nb_etudiant;
    if(total_page == 0) total_page = 1;

    if(init_page >= total_page) init_page = total_page - 1;
    if(init_page < 0) init_page = 0;

    int debut = init_page*nb_etudiant;
    int fin = qMin(debut+nb_etudiant,list_etudiants.size());

    my_model->removeRows(0, my_model->rowCount());
    for (int i = debut; i < fin; i++) {
        const Etudiant& e = list_etudiants[i];
        QList<QStandardItem*> ligne;

        QStandardItem* nom     = new QStandardItem(e.m_nom);
        QStandardItem* prenom  = new QStandardItem(e.m_prenom);
        QStandardItem* niveau  = new QStandardItem(e.m_niveau);
        QStandardItem* mention = new QStandardItem(e.m_mention);

        // Centrer le texte
        nom->setTextAlignment(Qt::AlignCenter);
        prenom->setTextAlignment(Qt::AlignCenter);
        niveau->setTextAlignment(Qt::AlignCenter);
        mention->setTextAlignment(Qt::AlignCenter);

        ligne << nom << prenom << niveau << mention;
        my_model->appendRow(ligne);
    }

    ui->btn_prev->setEnabled(init_page > 0);
    ui->btn_next->setEnabled(init_page < total_page - 1);

}

void MainWindow::screen_menu(const QModelIndex& index)
{
    QMenu menu(this);

    QAction* modifier = menu.addAction("Modifier");
    QAction* supprimer = menu.addAction("Supprimer");

    QAction* choix = menu.exec(QCursor::pos());

    if(choix == modifier)
        modifier_fichier(index);
    else if(choix == supprimer)
        supprimer_etudiant(index);
}

void MainWindow::supprimer_etudiant(const QModelIndex& index)
{
    QString nom = proxyModel->data(proxyModel->index(index.row(), 0)).toString();

    QMessageBox::StandardButton reponse = QMessageBox::question(
        this,
        "Confirmation",
        "Voulez-vous supprimer " + nom + " de la liste ?",
        QMessageBox::Yes | QMessageBox::No
        );

    if(reponse == QMessageBox::Yes)
    {
        QModelIndex sourceIndex = proxyModel->mapToSource(index);
        int row = sourceIndex.row();

        // Index réel dans list_etudiants
        int real_row = init_page * nb_etudiant + row;

        list_etudiants.removeAt(real_row); // ← utiliser real_row

        // Recréer exel depuis zéro
        // Réécrire tous les étudiants
        for (int i = 0; i < list_etudiants.size(); i++) {
            exel->write(i + 2, 1, list_etudiants[i].m_nom);
            exel->write(i + 2, 2, list_etudiants[i].m_prenom);
            exel->write(i + 2, 3, list_etudiants[i].m_niveau);
            exel->write(i + 2, 4, list_etudiants[i].m_mention);
        }

        // Effacer la dernière ligne devenue fantôme
        int derniere_ligne = list_etudiants.size() + 2;
        exel->write(derniere_ligne, 1, "");
        exel->write(derniere_ligne, 2, "");
        exel->write(derniere_ligne, 3, "");
        exel->write(derniere_ligne, 4, "");

        exel->write(1, 1, "Nom");
        exel->write(1, 2, "Prenom");
        exel->write(1, 3, "Niveau");
        exel->write(1, 4, "Mention");

        for (int i = 0; i < list_etudiants.size(); i++) {
            exel->write(i + 2, 1, list_etudiants[i].m_nom);
            exel->write(i + 2, 2, list_etudiants[i].m_prenom);
            exel->write(i + 2, 3, list_etudiants[i].m_niveau);
            exel->write(i + 2, 4, list_etudiants[i].m_mention);
        }

        fill_Modele(); // rafraîchit my_model depuis list_etudiants
    }
}

void MainWindow::modifier_fichier(const QModelIndex& index)
{
    // Récupérer l'index dans le modèle source
    QModelIndex sourceIndex = proxyModel->mapToSource(index);
    int row = sourceIndex.row();
    int real_row = init_page * nb_etudiant + row;

    Etudiant& e = list_etudiants[real_row];

    // Créer le dialogue
    QDialog dialog(this);
    dialog.setWindowTitle("Modifier l'étudiant");

    QFormLayout* form = new QFormLayout(&dialog);

    QLineEdit* nomEdit     = new QLineEdit(e.m_nom, &dialog);
    QLineEdit* prenomEdit  = new QLineEdit(e.m_prenom, &dialog);
    QComboBox* niveauEdit  = new QComboBox(&dialog);
    QComboBox* mentionEdit = new QComboBox(&dialog);

    niveauEdit->addItems({"L2", "L1", "L3", "M1", "M2"});
    mentionEdit->addItems({"MIT", "SVT", "MI", "Physique", "Chimie", "Mathématiques"});

    niveauEdit->setCurrentText(e.m_niveau);
    mentionEdit->setCurrentText(e.m_mention);

    form->addRow("Nom :",     nomEdit);
    form->addRow("Prénom :",  prenomEdit);
    form->addRow("Niveau :",  niveauEdit);
    form->addRow("Filière :", mentionEdit);

    QDialogButtonBox* buttons = new QDialogButtonBox(
        QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog
        );
    form->addRow(buttons);

    connect(buttons, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttons, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    if (dialog.exec() == QDialog::Accepted) {

        if (nomEdit->text().isEmpty() || prenomEdit->text().isEmpty()) {
            QMessageBox::warning(this, "Erreur", "Tous les champs sont obligatoires !");
            return;
        }
        // Mettre à jour la liste
        e.m_nom     = nomEdit->text();
        e.m_prenom  = prenomEdit->text();
        e.m_niveau  = niveauEdit->currentText();
        e.m_mention = mentionEdit->currentText();

        // Mettre à jour le modèle
        my_model->item(row, 0)->setText(e.m_nom);
        my_model->item(row, 1)->setText(e.m_prenom);
        my_model->item(row, 2)->setText(e.m_niveau);
        my_model->item(row, 3)->setText(e.m_mention);

        //Mettre a jour exel
        exel->write(row + 2, 1, e.m_nom);
        exel->write(row + 2, 2, e.m_prenom);
        exel->write(row + 2, 3, e.m_niveau);
        exel->write(row + 2, 4, e.m_mention);
    }
}
