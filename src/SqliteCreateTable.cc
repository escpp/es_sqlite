#include "es_sqlite/SqliteCreateTable.h"
#include <sstream>

SqliteCreateTable::SqliteCreateTable(const std::string &table_name) : m_table_name(table_name) {}

SqliteCreateTable &SqliteCreateTable::add(const SqliteField &field)
{
    m_fields[field.get_name()] = field;
    return *this;
}

SqliteCreateTable &SqliteCreateTable::add_field(const std::string& name, int type, int flags)
{
    SqliteField field(name, type, flags);
    m_fields[name] = field;
    return *this;
}

std::string SqliteCreateTable::to_sql(void) const
{
    if (m_fields.empty())
    {
        return ""; // 没有字段时返回空字符串
    }

    std::stringstream ss;
    ss << "CREATE TABLE " << m_table_name << " (\n";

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

bool SqliteCreateTable::execute(SqliteConnection& conn) const
{
    return conn.execute(to_sql());
}
