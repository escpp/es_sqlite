#pragma once

#include "es_sqlite/SqliteValue.h"
#include <string>

class SqliteFilter {
private:
    SqliteValue m_value;
    std::string m_operator;
    
public:
    /**
     * @brief 构造函数，创建过滤条件
     * @param value 过滤值
     * @param op 操作符，默认为"="
     */
    SqliteFilter(const SqliteValue& value, const std::string& op = "=");
    
    /**
     * @brief 便捷构造函数，创建整数过滤条件
     * @param name 字段名
     * @param op 操作符
     * @param value 整数值
     */
    SqliteFilter(const std::string& name, const std::string& op, int value);
    
    /**
     * @brief 便捷构造函数，创建浮点数过滤条件
     * @param name 字段名
     * @param op 操作符
     * @param value 浮点数值
     */
    SqliteFilter(const std::string& name, const std::string& op, double value);
    
    /**
     * @brief 便捷构造函数，创建字符串过滤条件
     * @param name 字段名
     * @param op 操作符
     * @param value 字符串值
     */
    SqliteFilter(const std::string& name, const std::string& op, const std::string& value);
    
    /**
     * @brief 生成过滤条件字符串
     * @return 过滤条件字符串，如 "name = 'John'"
     */
    std::string to_sql() const;
};
