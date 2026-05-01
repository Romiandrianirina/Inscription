#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QList>
#include <QStandardItemModel>
#include <QSortFilterProxyModel>
#include "etudiant.h"
#include "xlsxdocument.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class Etudiants;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void add_etudiant(Etudiant init);
    void obtain_list();
    void fill_Modele();
    void fill_Modele_complet();
    void modifier_fichier(const QModelIndex& index);
    void supprimer_etudiant(const QModelIndex& index);

    void closeEvent(QCloseEvent* event) override;


private slots:
    void screen_menu(const QModelIndex& index);
    void adding_etudiant();

private:
    Ui::Etudiants *ui;
    QXlsx::Document* exel;
    QList<Etudiant> list_etudiants;
    QStandardItemModel* my_model;
    QSortFilterProxyModel *proxyModel;
    int total_page;
    int init_page;
    const int nb_etudiant = 8;
};
#endif // MAINWINDOW_H
