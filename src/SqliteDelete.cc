#include "es_sqlite/SqliteDelete.h"
#include <sstream>

SqliteDelete::SqliteDelete(const std::string& table_name)
    : m_table_name(table_name) {
}

SqliteDelete& SqliteDelete::and_where(const SqliteFilter& filter) {
    m_and_filters.push_back(filter);
    return *this;
}

SqliteDelete& SqliteDelete::or_where(const SqliteFilter& filter) {
    m_or_filters.push_back(filter);
    return *this;
}

SqliteDelete& SqliteDelete::and_where(const std::string& name, const std::string& op, int value) {
    SqliteFilter filter(name, op, value);
    m_and_filters.push_back(filter);
    return *this;
}

SqliteDelete& SqliteDelete::and_where(const std::string& name, const std::string& op, double value) {
    SqliteFilter filter(name, op, value);
    m_and_filters.push_back(filter);
    return *this;
}

SqliteDelete& SqliteDelete::and_where(const std::string& name, const std::string& op, const std::string& value) {
    SqliteFilter filter(name, op, value);
    m_and_filters.push_back(filter);
    return *this;
}

SqliteDelete& SqliteDelete::or_where(const std::string& name, const std::string& op, int value) {
    SqliteFilter filter(name, op, value);
    m_or_filters.push_back(filter);
    return *this;
}

SqliteDelete& SqliteDelete::or_where(const std::string& name, const std::string& op, double value) {
    SqliteFilter filter(name, op, value);
    m_or_filters.push_back(filter);
    return *this;
}

SqliteDelete& SqliteDelete::or_where(const std::string& name, const std::string& op, const std::string& value) {
    SqliteFilter filter(name, op, value);
    m_or_filters.push_back(filter);
    return *this;
}

std::string SqliteDelete::to_sql() const {
    std::stringstream sql;
    sql << "DELETE FROM " << m_table_name;
    
    // 添加WHERE子句
    if (!m_and_filters.empty() || !m_or_filters.empty()) {
        sql << " WHERE ";
        
        // 添加AND条件
        for (size_t i = 0; i < m_and_filters.size(); ++i) {
            if (i > 0) sql << " AND ";
            sql << m_and_filters[i].to_sql();
        }
        
        // 添加OR条件
        if (!m_or_filters.empty()) {
            if (!m_and_filters.empty()) sql << " AND ";
            sql << "(";
            for (size_t i = 0; i < m_or_filters.size(); ++i) {
                if (i > 0) sql << " OR ";
                sql << m_or_filters[i].to_sql();
            }
            sql << ")";
        }
    }
    
    return sql.str();
}

bool SqliteDelete::execute(const SqliteConnection& conn) const
{
    return conn.execute(to_sql());
}
