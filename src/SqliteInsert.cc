#include "es_sqlite/SqliteInsert.h"
#include <sstream>
#include <stdexcept>

SqliteInsert::SqliteInsert(const std::string& table_name)
    : m_table_name(table_name) {
}

void SqliteInsert::add(const SqliteValue& value) {
    // m_values.emplace(value.get_name(), value);
    m_values[value.get_name()] = value;
}

SqliteInsert& SqliteInsert::set(const std::string& name, int value) {
    SqliteValue sql_value(SQLITE_INTEGER, name, std::to_string(value));
    m_values[name] = sql_value;
    return *this;
}

SqliteInsert& SqliteInsert::set(const std::string& name, double value) {
    SqliteValue sql_value(SQLITE_FLOAT, name, std::to_string(value));
    // m_values.emplace(name, sql_value);
    m_values[name] = sql_value;
    return *this;
}

SqliteInsert& SqliteInsert::set(const std::string& name, const std::string& value) {
    SqliteValue sql_value(SQLITE_TEXT, name, value);
    // m_values.emplace(name, sql_value);
    m_values[name] = sql_value;
    return *this;
}

SqliteInsert& SqliteInsert::set_blob(const std::string& name, const std::string& buffer) {
    SqliteValue sql_value(SQLITE_BLOB, name, buffer);
    // m_values.emplace(name, sql_value);
    m_values[name] = sql_value;
    return *this;
}

SqliteValue& SqliteInsert::operator[](const std::string& name)
{
    auto i = m_values.find(name);
    if (i == m_values.end()) {
        m_values[name] = SqliteValue(name);
    }
    return m_values[name];
}

const std::string SqliteInsert::to_sql() const {
    if (m_values.empty()) {
        throw std::runtime_error("No values to insert");
    }
    

    // 添加字段名
    std::string fields;
    std::string values;
    for (auto &i : m_values) {
        if (!fields.empty()) {
            fields += ", ";
            values += ", ";
        }

        fields += i.first;

        if (i.second.is_blob() || i.second.is_text()) {
            values += "'";
            values += i.second;
            values += "'";
        } else if (i.second.is_null()) {
            values += "NULL";
        } else {
            values += i.second;

        }
    }

    std::stringstream sql;
    sql 
        << "INSERT INTO " 
        << m_table_name 
        << " ("
        << fields
        << ") VALUES ("
        << values
        << ");";

    return sql.str();
}

bool SqliteInsert::execute(SqliteConnection& conn) const
{
    return conn.execute(to_sql());
}
