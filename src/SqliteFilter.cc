#include "es_sqlite/SqliteFilter.h"
#include <sstream>

SqliteFilter::SqliteFilter(const SqliteValue& value, const std::string& op)
    : m_value(value), m_operator(op) {
}

// 便捷构造函数实现
SqliteFilter::SqliteFilter(const std::string& name, const std::string& op, int value)
    : m_value(name, value), m_operator(op) {
}

SqliteFilter::SqliteFilter(const std::string& name, const std::string& op, double value)
    : m_value(name, value), m_operator(op) {
}

SqliteFilter::SqliteFilter(const std::string& name, const std::string& op, const std::string& value)
    : m_value(name, value), m_operator(op) {
}

std::string SqliteFilter::to_sql() const {
    std::stringstream condition;
    condition << m_value.get_name() << " " << m_operator << " ";
    
    if (m_value.is_text() || m_value.is_blob()) {
        // 对文本和BLOB值添加单引号
        condition << "'" << static_cast<std::string>(m_value) << "'";
    } else if (m_value.is_null()) {
        condition << "NULL";
    } else {
        // 数值类型直接使用
        condition << static_cast<std::string>(m_value);
    }
    
    return condition.str();
}
