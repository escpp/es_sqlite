#include "es_sqlite/SqliteSelect.h"
#include <sstream>

SqliteSelect::SqliteSelect(const std::string& table_name)
    : m_table_name(table_name), m_get_all(false) {
}

SqliteSelect& SqliteSelect::get(const std::string& column) {
    if (column == "*") {
        m_get_all = true;
        m_columns.clear();
    } else {
        m_columns.push_back(column);
    }
    return *this;
}

SqliteSelect& SqliteSelect::and_where(const SqliteFilter& filter) {
    m_and_filters.push_back(filter);
    return *this;
}

SqliteSelect& SqliteSelect::or_where(const SqliteFilter& filter) {
    m_or_filters.push_back(filter);
    return *this;
}

SqliteSelect& SqliteSelect::order_by(const std::string& order_by) {
    m_order_by = order_by;
    return *this;
}

SqliteSelect& SqliteSelect::limit(const std::string& limit) {
    m_limit = limit;
    return *this;
}

std::string SqliteSelect::to_sql() const {
    std::stringstream sql;
    sql << "SELECT ";
    
    // 添加列
    if (m_get_all || m_columns.empty()) {
        sql << "*";
    } else {
        for (size_t i = 0; i < m_columns.size(); ++i) {
            if (i > 0) sql << ", ";
            sql << m_columns[i];
        }
    }
    
    sql << " FROM " << m_table_name;
    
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
    
    // 添加ORDER BY子句
    if (!m_order_by.empty()) {
        sql << " ORDER BY " << m_order_by;
    }
    
    // 添加LIMIT子句
    if (!m_limit.empty()) {
        sql << " LIMIT " << m_limit;
    }
    
    return sql.str();
}

bool SqliteSelect::query(const SqliteConnection& conn, SqliteResult& result) const
{
    return conn.query(to_sql(), result);
}
