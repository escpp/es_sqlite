#include "es_sqlite/SqliteTable.h"
#include <sstream>

SqliteTable::SqliteTable(const std::string &table_name) : m_table_name(table_name) {}

SqliteTable &SqliteTable::add(const SqliteField &field)
{
    m_fields[field.get_name()] = field;
    return *this;
}

SqliteTable &SqliteTable::add_field(const std::string& name, int type, int flags)
{
    SqliteField field(name, type, flags);
    m_fields[name] = field;
    return *this;
}

std::string SqliteTable::to_sql(void) const
{
    if (m_fields.empty())
    {
        return ""; // 没有字段时返回空字符串
    }

    std::stringstream ss;
    ss << "CREATE TABLE IF NOT EXISTS " << m_table_name << " (\n";

    bool first = true;
    for (const auto &pair : m_fields)
    {
        if (!first)
        {
            ss << ",\n";
        }
        ss << "    " << pair.second.to_sql();
        first = false;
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
