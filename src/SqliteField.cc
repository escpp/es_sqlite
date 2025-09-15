#include "es_sqlite/SqliteField.h"
#include <sstream>

SqliteField::SqliteField()
    : m_name(""), m_type(TEXT), m_flags(0) {
}

SqliteField::SqliteField(const std::string& name, int type, int flags)
    : m_name(name), m_type(type), m_flags(flags) {
}

void SqliteField::set(int type, int flags) 
{
    m_type = type;
    m_flags = flags;
}

const std::string& SqliteField::get_name() const {
    return m_name;
}

int SqliteField::get_type() const {
    return m_type;
}

int SqliteField::get_flags() const {
    return m_flags;
}

bool SqliteField::has_flag(int flag) const {
    return (m_flags & flag) != 0;
}

SqliteField& SqliteField::set_name(const std::string &name)
{
    m_name = name;
    return *this;
}

SqliteField& SqliteField::set_flag(int flag) {
    m_flags |= flag;
    return *this;
}

void SqliteField::clear_flag(int flag) {
    m_flags &= ~flag;
}

std::string SqliteField::to_sql_type() const {
    switch (m_type) {
        case INT:
            return "INTEGER";
        case FLOAT:
            return "REAL";
        case TEXT:
            return "TEXT";
        case BLOB:
            return "BLOB";
        default:
            return "TEXT"; // 默认类型
    }
}

std::string SqliteField::to_sql() const {
    std::stringstream ss;
    ss << m_name << " " << to_sql_type();
    
    // 添加标志位对应的SQL约束
    if (has_flag(IS_PRIMARY)) {
        ss << " PRIMARY KEY";
    }
    if (has_flag(IS_UNIQUE)) {
        ss << " UNIQUE";
    }
    if (has_flag(IS_NOT_NULL)) {
        ss << " NOT NULL";
    }
    
    return ss.str();
}
