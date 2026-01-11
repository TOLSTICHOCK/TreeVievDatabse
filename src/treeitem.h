#ifndef TREEITEM_H
#define TREEITEM_H

#include <QString>
#include <QList>
#include <QVariant>

class TreeItem {
public:
    explicit TreeItem(const QString &name = "", const QString &value = "", TreeItem *parent = nullptr);
    ~TreeItem();

    // Управление детьми
    void appendChild(TreeItem *child);
    void removeChild(TreeItem *child);
    TreeItem *child(int row) const;
    int childCount() const;
    int row() const;

    // Данные элемента
    QString name() const { return m_name; }
    void setName(const QString &name) { m_name = name; }
    
    QString value() const { return m_value; }
    void setValue(const QString &value) { m_value = value; }
    
    TreeItem *parent() const { return m_parent; }
    void setParent(TreeItem *parent) { m_parent = parent; }

    // Клонирование элемента
    TreeItem *clone() const;

private:
    QString m_name;
    QString m_value;
    TreeItem *m_parent;
    QList<TreeItem *> m_children;
};

#endif // TREEITEM_H
