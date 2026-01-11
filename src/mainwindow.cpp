#include "mainwindow.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QMenu>
#include <QAction>
#include <QMessageBox>
#include <QInputDialog>
#include <QLabel>
#include <QGroupBox>

// Окно редактирования элемента
EditDialog::EditDialog(const QString &name, const QString &value, QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("Редактировать элемент");
    setGeometry(300, 300, 400, 150);

    QVBoxLayout *layout = new QVBoxLayout(this);

    QLabel *nameLabel = new QLabel("Название:");
    m_nameEdit = new QLineEdit(name);
    layout->addWidget(nameLabel);
    layout->addWidget(m_nameEdit);

    QLabel *valueLabel = new QLabel("Значение:");
    m_valueEdit = new QLineEdit(value);
    layout->addWidget(valueLabel);
    layout->addWidget(m_valueEdit);

    QHBoxLayout *btnLayout = new QHBoxLayout();
    //QPushButton{ background - color: lime; };
    QPushButton *okBtn = new QPushButton("OK");
    QPushButton *cancelBtn = new QPushButton("Отмена");
    btnLayout->addWidget(okBtn);
    btnLayout->addWidget(cancelBtn);
    layout->addLayout(btnLayout);

    connect(okBtn, &QPushButton::clicked, this, &QDialog::accept);
    connect(cancelBtn, &QPushButton::clicked, this, &QDialog::reject);

    setLayout(layout);
}

// Инициализация интерфейса и окна
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), m_selectedItem(nullptr), m_selectedTree(nullptr)
{
    setWindowTitle("Управление древовидной БД");
    setGeometry(100, 100, 1200, 700);

    setupUI();
    refreshTrees();
}

MainWindow::~MainWindow()
{
}

void MainWindow::setupUI()
{
    QWidget *centralWidget = new QWidget(this);
    QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);

    // Верхняя панель с кнопками
    QHBoxLayout *topLayout = new QHBoxLayout();
    m_loadBtn = new QPushButton("Загрузить БД в КЭШ");
    m_applyBtn = new QPushButton("Применить изменения");
    m_resetBtn = new QPushButton("Очистить КЭШ");

    topLayout->addWidget(m_loadBtn);
    topLayout->addWidget(m_applyBtn);
    topLayout->addWidget(m_resetBtn);
    topLayout->addStretch();

    mainLayout->addLayout(topLayout);

    // Основной раздел с двумя деревьями
    QHBoxLayout *treeLayout = new QHBoxLayout();

    // Левая часть - БД
    QGroupBox *dbGroup = new QGroupBox("База данных (БД)");
    QVBoxLayout *dbLayout = new QVBoxLayout();
    m_dbTree = new QTreeWidget();
    m_dbTree->setHeaderLabels({"Название", "Значение"});
    m_dbTree->setContextMenuPolicy(Qt::CustomContextMenu);
    m_dbStatus = new QLabel("Статус: Готово");
    dbLayout->addWidget(m_dbTree);
    dbLayout->addWidget(m_dbStatus);
    dbGroup->setLayout(dbLayout);

    // Правая часть - КЭШ
    QGroupBox *cacheGroup = new QGroupBox("Локальный кэш (КЭШ)");
    QVBoxLayout *cacheLayout = new QVBoxLayout();
    m_cacheTree = new QTreeWidget();
    m_cacheTree->setHeaderLabels({"Название", "Значение"});
    m_cacheTree->setContextMenuPolicy(Qt::CustomContextMenu);
    m_cacheStatus = new QLabel("Статус: Пусто");
    cacheLayout->addWidget(m_cacheTree);
    cacheLayout->addWidget(m_cacheStatus);
    cacheGroup->setLayout(cacheLayout);

    treeLayout->addWidget(dbGroup);
    treeLayout->addWidget(cacheGroup);

    mainLayout->addLayout(treeLayout);

    // Подключение контекстных меню
    connect(m_dbTree, &QTreeWidget::customContextMenuRequested,
            this, &MainWindow::onDatabaseContextMenu);
    connect(m_cacheTree, &QTreeWidget::customContextMenuRequested,
            this, &MainWindow::onCacheContextMenu);

    // Подключение кнопок
    connect(m_loadBtn, &QPushButton::clicked, this, &MainWindow::onLoadCache);
    connect(m_applyBtn, &QPushButton::clicked, this, &MainWindow::onApplyChanges);
    connect(m_resetBtn, &QPushButton::clicked, this, &MainWindow::onResetCache);

    setCentralWidget(centralWidget);
}

void MainWindow::refreshTrees()
{
    // Очистка деревьев
    m_dbTree->clear();
    m_cacheTree->clear();

    // Заполнение БД
    if (m_database.root()) {
        populateTree(m_dbTree, m_database.root());
    }

    // Заполнение КЭШ
    if (m_cache.root()) {
        populateTree(m_cacheTree, m_cache.root());
        m_cacheStatus->setText("Статус: Содержит данные");
    } else {
        m_cacheStatus->setText("Статус: Пусто");
    }

    if (m_dbTree->topLevelItemCount() > 0) {
        m_dbTree->expandItem(m_dbTree->topLevelItem(0));
    }
}

void MainWindow::populateTree(QTreeWidget *tree, TreeItem *item)
{
    if (!item)
        return;

    QTreeWidgetItem *treeItem = new QTreeWidgetItem();
    treeItem->setText(0, item->name());
    treeItem->setText(1, item->value());
    treeItem->setData(0, Qt::UserRole, QVariant::fromValue((void *)item));

    tree->addTopLevelItem(treeItem);

    for (int i = 0; i < item->childCount(); ++i) {
        addChildItemsHelper(tree, treeItem, item->child(i));
    }
}

void MainWindow::addChildItemsHelper(QTreeWidget *tree, QTreeWidgetItem *parentItem, TreeItem *item)
{
    if (!item)
        return;

    QTreeWidgetItem *treeItem = new QTreeWidgetItem();
    treeItem->setText(0, item->name());
    treeItem->setText(1, item->value());
    treeItem->setData(0, Qt::UserRole, QVariant::fromValue((void *)item));

    parentItem->addChild(treeItem);

    for (int i = 0; i < item->childCount(); ++i) {
        addChildItemsHelper(tree, treeItem, item->child(i));
    }
}

void MainWindow::onDatabaseContextMenu(const QPoint &pos)
{
    QTreeWidgetItem *item = m_dbTree->itemAt(pos);
    if (!item)
        return;

    m_selectedItem = static_cast<TreeItem *>(item->data(0, Qt::UserRole).value<void *>());
    m_selectedTree = m_dbTree;

    QMenu menu;
    QAction *addAction = menu.addAction("Добавить элемент");
    QAction *editAction = menu.addAction("Редактировать");
    QAction *removeAction = menu.addAction("Удалить");

    QAction *result = menu.exec(m_dbTree->mapToGlobal(pos));

    if (result == addAction)
        onAddItem();
    else if (result == editAction)
        onEditItem();
    else if (result == removeAction)
        onRemoveItem();
}

void MainWindow::onCacheContextMenu(const QPoint &pos)
{
    QTreeWidgetItem *item = m_cacheTree->itemAt(pos);
    if (!item)
        return;

    m_selectedItem = static_cast<TreeItem *>(item->data(0, Qt::UserRole).value<void *>());
    m_selectedTree = m_cacheTree;

    QMenu menu;
    QAction *editAction = menu.addAction("Редактировать");
    QAction *removeAction = menu.addAction("Удалить");

    QAction *result = menu.exec(m_cacheTree->mapToGlobal(pos));

    if (result == editAction)
        onEditItem();
    else if (result == removeAction)
        onRemoveItem();
}

void MainWindow::onAddItem()
{
    if (!m_selectedItem || m_selectedTree != m_dbTree)
        return;

    bool ok;
    QString name = QInputDialog::getText(this, "Добавить элемент", "Название:", QLineEdit::Normal, "", &ok);
    if (!ok || name.isEmpty())
        return;

    QString value = QInputDialog::getText(this, "Добавить элемент", "Значение:", QLineEdit::Normal, "", &ok);
    if (!ok)
        return;

    TreeItem *newItem = new TreeItem(name, value);
    m_selectedItem->appendChild(newItem);

    refreshTrees();
    m_dbStatus->setText("Статус: Элемент добавлен в БД");
}

void MainWindow::onRemoveItem()
{
    if (!m_selectedItem || m_selectedItem == m_database.root())
        return;

    TreeItem *parent = m_selectedItem->parent();
    if (parent) {
        parent->removeChild(m_selectedItem);
        refreshTrees();
        
        if (m_selectedTree == m_dbTree)
            m_dbStatus->setText("Статус: Элемент удален из БД");
        else
            m_cacheStatus->setText("Статус: Элемент удален из КЭШ");
    }
}

void MainWindow::onEditItem()
{
    if (!m_selectedItem)
        return;

    EditDialog dialog(m_selectedItem->name(), m_selectedItem->value(), this);
    if (dialog.exec() == QDialog::Accepted) {
        m_selectedItem->setName(dialog.getName());
        m_selectedItem->setValue(dialog.getValue());
        refreshTrees();
        
        if (m_selectedTree == m_dbTree)
            m_dbStatus->setText("Статус: Элемент отредактирован в БД");
        else
            m_cacheStatus->setText("Статус: Элемент отредактирован в КЭШ");
    }
}

void MainWindow::onLoadCache()
{
    m_cache.clear();
    TreeItem *cachedRoot = m_database.getCache();
    m_cache.setRoot(cachedRoot);
    refreshTrees();
    m_cacheStatus->setText("Статус: БД загружена в КЭШ");
}

void MainWindow::onApplyChanges()
{
    if (m_cache.isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "КЭШ пуст. Загрузите БД в КЭШ сначала.");
        return;
    }

    TreeItem *cachedRoot = m_cache.root();
    if (cachedRoot) {
        m_database.applyChanges(cachedRoot->clone());
        m_cache.setRoot(nullptr);
        refreshTrees();
        QMessageBox::information(this, "Успех", "Изменения успешно применены к БД.");
        m_dbStatus->setText("Статус: Изменения из КЭШ применены");
        m_cacheStatus->setText("Статус: КЭШ очищен");
    }
}

void MainWindow::onResetCache()
{
    m_cache.clear();
    refreshTrees();
    m_cacheStatus->setText("Статус: КЭШ очищен");
}
