#include "es_sqlite/SqliteTable.h"
#include <sstream>

SqliteTable::SqliteTable(const std::string &table_name) : m_table_name(table_name) {}

const std::string& SqliteTable::get_name(void) const
{
    return m_table_name;
}

SqliteTable &SqliteTable::add(const SqliteField &field)
{
    const std::string name = field.get_name();
    if (m_fields_order.find(name) == m_fields_order.end()) {
        m_fields_order[name] = m_fields_order.size();
    }
    m_fields[name] = field;
    return *this;
}

SqliteTable &SqliteTable::add_field(const std::string& name, int type, int flags)
{
    SqliteField field(name, type, flags);
    if (m_fields_order.find(name) == m_fields_order.end()) {
        m_fields_order[name] = m_fields_order.size();
    }
    m_fields[name] = field;
    return *this;
}

SqliteField& SqliteTable::operator[](const std::string& name)
{
    if (m_fields_order.find(name) == m_fields_order.end()) {
        m_fields_order[name] = m_fields_order.size();
    }
    return m_fields[name].set_name(name);
}

std::string SqliteTable::to_sql(void) const
{
    if (m_fields.empty()) {
        return ""; // 没有字段时返回空字符串
    }

    std::map<int,std::string> fields_sorted;
    for (const auto &pair : m_fields_order) {
        fields_sorted[pair.second] = pair.first;
    }

    std::stringstream ss;
    ss << "CREATE TABLE IF NOT EXISTS " << m_table_name << " (\n";

    for (auto &i : fields_sorted) {
        auto x = m_fields.find(i.second);
        if (x == m_fields.end()) {
            continue;
        }

        if (i.first > 0) {
            ss << ",\n";
        }
        ss << "    " << x->second.to_sql();
    }

    ss << "\n);";
    return ss.str();
}

bool SqliteTable::drop(const SqliteConnection& conn) const
{
    const std::string sql = "DROP TABLE IF EXISTS " + m_table_name;
    return conn.execute(sql);
}

bool SqliteTable::is_exists(const SqliteConnection& conn) const
{
    std::string sql = "SELECT name FROM sqlite_master WHERE type='table' AND name='" + m_table_name + "';";
    return conn.execute(sql);
}

bool SqliteTable::create(const SqliteConnection& conn) const
{
    return conn.execute(to_sql());
}
