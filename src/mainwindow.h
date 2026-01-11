#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTreeWidget>
#include <QPushButton>
#include <QLabel>
#include <QDialog>
#include <QLineEdit>
#include "database.h"
#include "cache.h"

class EditDialog : public QDialog {
    Q_OBJECT
public:
    EditDialog(const QString &name, const QString &value, QWidget *parent = nullptr);
    QString getName() const { return m_nameEdit->text(); }
    QString getValue() const { return m_valueEdit->text(); }

private:
    QLineEdit *m_nameEdit;
    QLineEdit *m_valueEdit;
};

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onDatabaseContextMenu(const QPoint &pos);
    void onCacheContextMenu(const QPoint &pos);
    void onAddItem();
    void onRemoveItem();
    void onEditItem();
    void onLoadCache();
    void onApplyChanges();
    void onResetCache();

private:
    void setupUI();
    void refreshTrees();
    void populateTree(QTreeWidget *tree, TreeItem *item);
    void addChildItemsHelper(QTreeWidget *tree, QTreeWidgetItem *parentItem, TreeItem *item);

    Database m_database;
    Cache m_cache;

    QTreeWidget *m_dbTree;
    QTreeWidget *m_cacheTree;
    QPushButton *m_loadBtn;
    QPushButton *m_applyBtn;
    QPushButton *m_resetBtn;
    QLabel *m_dbStatus;
    QLabel *m_cacheStatus;

    TreeItem *m_selectedItem;
    QTreeWidget *m_selectedTree;
};

#endif // MAINWINDOW_H
