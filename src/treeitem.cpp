#include "treeitem.h"

TreeItem::TreeItem(const QString &name, const QString &value, TreeItem *parent)
    : m_name(name), m_value(value), m_parent(parent)
{
}

TreeItem::~TreeItem()
{
    qDeleteAll(m_children);
}

void TreeItem::appendChild(TreeItem *child)
{
    if (child) {
        child->setParent(this);
        m_children.append(child);
    }
}

void TreeItem::removeChild(TreeItem *child)
{
    m_children.removeAll(child);
    delete child;
}

TreeItem *TreeItem::child(int row) const
{
    if (row >= 0 && row < m_children.size())
        return m_children[row];
    return nullptr;
}

int TreeItem::childCount() const
{
    return m_children.size();
}

int TreeItem::row() const
{
    if (m_parent)
        return m_parent->m_children.indexOf(const_cast<TreeItem *>(this));
    return 0;
}

TreeItem *TreeItem::clone() const
{
    TreeItem *cloned = new TreeItem(m_name, m_value);
    for (TreeItem *child : m_children) {
        cloned->appendChild(child->clone());
    }
    return cloned;
}
