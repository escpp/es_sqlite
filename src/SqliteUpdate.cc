#include "es_sqlite/SqliteUpdate.h"
#include <sstream>
#include <stdexcept>

SqliteUpdate::SqliteUpdate(const std::string& table_name)
    : m_table_name(table_name) {
}

SqliteUpdate& SqliteUpdate::set(const SqliteValue& value) {
    m_values[value.get_name()] = value;
    return *this;
}

SqliteUpdate& SqliteUpdate::set(const std::string& name, int value) {
    SqliteValue sql_value(SQLITE_INTEGER, name, std::to_string(value));
    m_values[name] = sql_value;
    return *this;
}

SqliteUpdate& SqliteUpdate::set(const std::string& name, const double& value) {
    SqliteValue sql_value(SQLITE_FLOAT, name, std::to_string(value));
    m_values[name] = sql_value;
    return *this;
}

SqliteUpdate& SqliteUpdate::set(const std::string& name, const std::string& value) {
    SqliteValue sql_value(SQLITE_TEXT, name, value);
    m_values[name] = sql_value;
    return *this;
}

SqliteValue& SqliteUpdate::operator[](const std::string& name) {
    if (m_values.find(name) == m_values.end()) {
        m_values[name] = SqliteValue(name);
    }
    return m_values[name];
}

SqliteUpdate& SqliteUpdate::and_where(const SqliteFilter& filter) {
    m_and_filters.push_back(filter);
    return *this;
}

SqliteUpdate& SqliteUpdate::or_where(const SqliteFilter& filter) {
    m_or_filters.push_back(filter);
    return *this;
}

SqliteUpdate& SqliteUpdate::and_where(const std::string& name, const std::string& op, int value) {
    SqliteFilter filter(name, op, value);
    m_and_filters.push_back(filter);
    return *this;
}

SqliteUpdate& SqliteUpdate::and_where(const std::string& name, const std::string& op, double value) {
    SqliteFilter filter(name, op, value);
    m_and_filters.push_back(filter);
    return *this;
}

SqliteUpdate& SqliteUpdate::and_where(const std::string& name, const std::string& op, const std::string& value) {
    SqliteFilter filter(name, op, value);
    m_and_filters.push_back(filter);
    return *this;
}

SqliteUpdate& SqliteUpdate::or_where(const std::string& name, const std::string& op, int value) {
    SqliteFilter filter(name, op, value);
    m_or_filters.push_back(filter);
    return *this;
}

SqliteUpdate& SqliteUpdate::or_where(const std::string& name, const std::string& op, double value) {
    SqliteFilter filter(name, op, value);
    m_or_filters.push_back(filter);
    return *this;
}

SqliteUpdate& SqliteUpdate::or_where(const std::string& name, const std::string& op, const std::string& value) {
    SqliteFilter filter(name, op, value);
    m_or_filters.push_back(filter);
    return *this;
}

std::string SqliteUpdate::to_sql() const {
    if (m_values.empty()) {
        throw std::runtime_error("No values to update");
    }
    
    std::stringstream sql;
    sql << "UPDATE " << m_table_name << " SET ";

    int index = 0;
    for (auto &i : m_values) {
        if (index++ > 0) {
            sql << ", ";
        }

        // text and blob
        if (i.second.is_text() || i.second.is_blob()) {
            sql << i.first << " = '" << i.second.get_text() << "'";
            continue;
        } 
        
        // null
        if (i.second.is_null()) {
            sql << i.first << " = NULL, ";
            continue;
        }

        // int and float
        sql << i.first << " = " << i.second.get_text();
    }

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

bool SqliteUpdate::execute(const SqliteConnection& conn) const
{
    return conn.execute(to_sql());
}
