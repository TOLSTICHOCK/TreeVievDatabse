#include "database.h"

Database::Database() : m_root(nullptr)
{
    initializeSampleData();
}

Database::~Database()
{
    delete m_root;
}

void Database::initializeSampleData()
{
    // Создание корневого элемента
    m_root = new TreeItem("Компания", "Корневой элемент");

    // Отдел 1: Разработка
    TreeItem *dev = new TreeItem("Разработка", "Отдел ПО");
    m_root->appendChild(dev);

    TreeItem *backend = new TreeItem("Backend", "Backend");
    dev->appendChild(backend);
    backend->appendChild(new TreeItem("Database", "PostgreSQL"));
    backend->appendChild(new TreeItem("API", "REST"));

    TreeItem *frontend = new TreeItem("Frontend", "");
    dev->appendChild(frontend);
    frontend->appendChild(new TreeItem("Web", "React"));
    frontend->appendChild(new TreeItem("Mobile", "React Native"));

    // Отдел 2: Маркетинг
    TreeItem *marketing = new TreeItem("Маркетинг", "Отдел маркетинга");
    m_root->appendChild(marketing);
    marketing->appendChild(new TreeItem("Социальные сети", ""));
    marketing->appendChild(new TreeItem("Реклама", ""));

    // Отдел 3: HR
    TreeItem *hr = new TreeItem("Кадры", "Отдел персонала");
    m_root->appendChild(hr);
    hr->appendChild(new TreeItem("Набор", ""));
    hr->appendChild(new TreeItem("Обучение", ""));

    // Отдел 4: Администрация
    TreeItem *admin = new TreeItem("Администрация", "");
    m_root->appendChild(admin);
    admin->appendChild(new TreeItem("Финансы", ""));
    admin->appendChild(new TreeItem("Юридический", ""));
}

TreeItem *Database::getCache() const
{
    if (m_root)
        return m_root->clone();
    return nullptr;
}

void Database::applyChanges(TreeItem *newRoot)
{
    if (m_root)
        delete m_root;
    m_root = newRoot;
}

TreeItem *Database::findItem(const QString &name, TreeItem *startFrom)
{
    TreeItem *current = startFrom ? startFrom : m_root;

    if (!current)
        return nullptr;

    if (current->name() == name)
        return current;

    for (int i = 0; i < current->childCount(); ++i) {
        TreeItem *found = findItem(name, current->child(i));
        if (found)
            return found;
    }

    return nullptr;
}

QString Database::serialize() const
{
    QString output;
    if (m_root) {
        serializeItem(m_root, output, 0);
    }
    return output;
}

void Database::serializeItem(TreeItem *item, QString &output, int level) const
{
    if (!item)
        return;

    QString indent(level * 2, ' ');
    output += indent + "- " + item->name();
    if (!item->value().isEmpty())
        output += " (" + item->value() + ")";
    output += "\n";

    for (int i = 0; i < item->childCount(); ++i) {
        serializeItem(item->child(i), output, level + 1);
    }
}
