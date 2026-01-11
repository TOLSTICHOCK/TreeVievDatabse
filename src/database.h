#ifndef DATABASE_H
#define DATABASE_H

#include "treeitem.h"
#include <QString>

class Database {
public:
    Database();
    ~Database();

    // Инициализация с примерными данными
    void initializeSampleData();

    // Получение корневого элемента
    TreeItem *root() const { return m_root; }

    // Получение копии для кэша
    TreeItem *getCache() const;

    // Применение изменений из кэша
    void applyChanges(TreeItem *newRoot);

    // Поиск элемента по имени
    TreeItem *findItem(const QString &name, TreeItem *startFrom = nullptr);

    // Получить строковое представление БД
    QString serialize() const;

private:
    TreeItem *m_root;

    // Вспомогательная функция для сериализации
    void serializeItem(TreeItem *item, QString &output, int level) const;
};

#endif // DATABASE_H
