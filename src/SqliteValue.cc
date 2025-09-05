#include "es_sqlite/SqliteValue.h"
#include <stdexcept>
#include <string>

SqliteValue::SqliteValue() : m_type(SQLITE_NULL), m_name(""), m_value("") {}

SqliteValue::SqliteValue(const std::string &name) 
    : m_type(SQLITE_NULL), m_name(name), m_value("") {}

SqliteValue::SqliteValue(int type, const std::string &name,
                         const std::string &value)
    : m_type(type), m_name(name), m_value(value) {}

// 便捷构造函数实现
SqliteValue::SqliteValue(const std::string &name, int value)
    : m_type(SQLITE_INTEGER), m_name(name), m_value(std::to_string(value)) {}

SqliteValue::SqliteValue(const std::string &name, double value)
    : m_type(SQLITE_FLOAT), m_name(name), m_value(std::to_string(value)) {}

SqliteValue::SqliteValue(const std::string &name, const std::string &value)
    : m_type(SQLITE_TEXT), m_name(name), m_value(value) {}

// 类型检查方法
bool SqliteValue::is_int() const { return m_type == SQLITE_INTEGER; }
bool SqliteValue::is_double() const { return m_type == SQLITE_FLOAT; }
bool SqliteValue::is_text() const { return m_type == SQLITE_TEXT; }
bool SqliteValue::is_blob() const { return m_type == SQLITE_BLOB; }
bool SqliteValue::is_null() const { return m_type == SQLITE_NULL; }

// 获取值的方法
int SqliteValue::get_int() const {
  if (is_int()) {
    return std::stoi(m_value);
  }
  return 0;
}

double SqliteValue::get_double() const {
  if (is_double()) {
    return std::stod(m_value);
  }
  return 0.0;
}

const std::string &SqliteValue::get_text() const { return m_value; }
const std::string &SqliteValue::get_string() const { return m_value; }
int SqliteValue::get_type() const { return m_type; }
const std::string &SqliteValue::get_name() const { return m_name; }

bool SqliteValue::operator=(int value)
{
    if (is_null()) {
        m_type = SQLITE_INTEGER;
    }

    if (is_int()) {
        m_value = std::to_string(value);
        return true;
    }

    return false;
}

bool SqliteValue::operator=(const double &value)
{
    if (is_null()) {
        m_type = SQLITE_FLOAT;
    }

    if (is_double()) {
        m_value = std::to_string(value);
        return true;
    }

    return false;
}

bool SqliteValue::operator=(const std::string &value)
{
    if (is_null()) {
        m_type = SQLITE_TEXT;
    }

    if (is_text() || is_blob()) {
        m_value = value;
        return true;
    }
    
    return false;
}

// 转换为字符串（向后兼容）
SqliteValue::operator std::string() const { return m_value; }

const SqliteValue &SqliteValue::get_empty_instance() {
  static SqliteValue empty_value;
  return empty_value;
}
