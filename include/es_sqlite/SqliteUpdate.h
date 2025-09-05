#pragma once

#include "es_sqlite/SqliteValue.h"
#include "es_sqlite/SqliteFilter.h"
#include "es_sqlite/SqliteConnection.h"
#include <string>
#include <vector>

class SqliteUpdate {
private:
    std::string m_table_name;
    std::map<std::string,SqliteValue> m_values;
    std::vector<SqliteFilter> m_and_filters;
    std::vector<SqliteFilter> m_or_filters;
    
public:
    /**
     * @brief 构造函数，指定要更新的表名
     * @param table_name 表名
     */
    SqliteUpdate(const std::string& table_name);
    
    /**
     * @brief 设置要更新的值
     * @param value 要更新的SqliteValue对象
     * @return SqliteUpdate对象的引用，支持链式调用
     */
    SqliteUpdate& set(const SqliteValue& value);
    
    /**
     * @brief 设置整数值
     * @param name 字段名
     * @param value 整数值
     * @return SqliteUpdate对象的引用，支持链式调用
     */
    SqliteUpdate& set(const std::string& name, int value);
    
    /**
     * @brief 设置浮点数值
     * @param name 字段名
     * @param value 浮点数值
     * @return SqliteUpdate对象的引用，支持链式调用
     */
    SqliteUpdate& set(const std::string& name, const double& value);
    
    /**
     * @brief 设置文本值
     * @param name 字段名
     * @param value 文本值
     * @return SqliteUpdate对象的引用，支持链式调用
     */
    SqliteUpdate& set(const std::string& name, const std::string& value);

    /**
     * @brief 获取要更新的值
     * @param name 字段名
     * @return 对应字段的SqliteValue对象
     */
    SqliteValue& operator[](const std::string& name);
    
    /**
     * @brief 添加AND过滤条件
     * @param filter 过滤条件
     * @return SqliteUpdate对象的引用，支持链式调用
     */
    SqliteUpdate& and_where(const SqliteFilter& filter);
    
    /**
     * @brief 添加AND过滤条件（便捷方法）
     * @param name 字段名
     * @param op 操作符
     * @param value 整数值
     * @return SqliteUpdate对象的引用，支持链式调用
     */
    SqliteUpdate& and_where(const std::string& name, const std::string& op, int value);
    
    /**
     * @brief 添加AND过滤条件（便捷方法）
     * @param name 字段名
     * @param op 操作符
     * @param value 浮点数值
     * @return SqliteUpdate对象的引用，支持链式调用
     */
    SqliteUpdate& and_where(const std::string& name, const std::string& op, double value);
    
    /**
     * @brief 添加AND过滤条件（便捷方法）
     * @param name 字段名
     * @param op 操作符
     * @param value 字符串值
     * @return SqliteUpdate对象的引用，支持链式调用
     */
    SqliteUpdate& and_where(const std::string& name, const std::string& op, const std::string& value);
    
    /**
     * @brief 添加OR过滤条件
     * @param filter 过滤条件
     * @return SqliteUpdate对象的引用，支持链式调用
     */
    SqliteUpdate& or_where(const SqliteFilter& filter);
    
    /**
     * @brief 添加OR过滤条件（便捷方法）
     * @param name 字段名
     * @param op 操作符
     * @param value 整数值
     * @return SqliteUpdate对象的引用，支持链式调用
     */
    SqliteUpdate& or_where(const std::string& name, const std::string& op, int value);
    
    /**
     * @brief 添加OR过滤条件（便捷方法）
     * @param name 字段名
     * @param op 操作符
     * @param value 浮点数值
     * @return SqliteUpdate对象的引用，支持链式调用
     */
    SqliteUpdate& or_where(const std::string& name, const std::string& op, double value);
    
    /**
     * @brief 添加OR过滤条件（便捷方法）
     * @param name 字段名
     * @param op 操作符
     * @param value 字符串值
     * @return SqliteUpdate对象的引用，支持链式调用
     */
    SqliteUpdate& or_where(const std::string& name, const std::string& op, const std::string& value);
    
    /**
     * @brief 生成UPDATE SQL语句
     * @return 完整的UPDATE SQL语句
     */
    std::string to_sql() const;
    
    /**
     * @brief 执行UPDATE操作
     * @param conn SQLite连接对象
     * @return 执行是否成功
     */
    bool execute(const SqliteConnection& conn) const;
};
