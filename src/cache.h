#ifndef CACHE_H
#define CACHE_H

#include "treeitem.h"

class Cache {
public:
    Cache() : m_root(nullptr) {}
    ~Cache() { if (m_root) delete m_root; }

    // Установить корневой элемент кэша
    void setRoot(TreeItem *root) { m_root = root; }

    // Получить корневой элемент кэша
    TreeItem *root() const { return m_root; }

    // Очистить кэш
    void clear() {
        if (m_root) {
            delete m_root;
            m_root = nullptr;
        }
    }

    // Проверить, пуст ли кэш
    bool isEmpty() const { return m_root == nullptr; }

private:
    TreeItem *m_root;
};

#endif // CACHE_H
