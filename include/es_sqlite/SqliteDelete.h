#pragma once

#include "es_sqlite/SqliteFilter.h"
#include "es_sqlite/SqliteConnection.h"
#include <string>
#include <vector>

class SqliteDelete {
private:
    std::string m_table_name;
    std::vector<SqliteFilter> m_and_filters;
    std::vector<SqliteFilter> m_or_filters;
    
public:
    /**
     * @brief 构造函数，指定要删除数据的表名
     * @param table_name 表名
     */
    SqliteDelete(const std::string& table_name);
    
    /**
     * @brief 添加AND过滤条件
     * @param filter 过滤条件
     * @return SqliteDelete对象的引用，支持链式调用
     */
    SqliteDelete& and_where(const SqliteFilter& filter);
    
    /**
     * @brief 添加AND过滤条件（便捷方法）
     * @param name 字段名
     * @param op 操作符
     * @param value 整数值
     * @return SqliteDelete对象的引用，支持链式调用
     */
    SqliteDelete& and_where(const std::string& name, const std::string& op, int value);
    
    /**
     * @brief 添加AND过滤条件（便捷方法）
     * @param name 字段名
     * @param op 操作符
     * @param value 浮点数值
     * @return SqliteDelete对象的引用，支持链式调用
     */
    SqliteDelete& and_where(const std::string& name, const std::string& op, double value);
    
    /**
     * @brief 添加AND过滤条件（便捷方法）
     * @param name 字段名
     * @param op 操作符
     * @param value 字符串值
     * @return SqliteDelete对象的引用，支持链式调用
     */
    SqliteDelete& and_where(const std::string& name, const std::string& op, const std::string& value);
    
    /**
     * @brief 添加OR过滤条件
     * @param filter 过滤条件
     * @return SqliteDelete对象的引用，支持链式调用
     */
    SqliteDelete& or_where(const SqliteFilter& filter);
    
    /**
     * @brief 添加OR过滤条件（便捷方法）
     * @param name 字段名
     * @param op 操作符
     * @param value 整数值
     * @return SqliteDelete对象的引用，支持链式调用
     */
    SqliteDelete& or_where(const std::string& name, const std::string& op, int value);
    
    /**
     * @brief 添加OR过滤条件（便捷方法）
     * @param name 字段名
     * @param op 操作符
     * @param value 浮点数值
     * @return SqliteDelete对象的引用，支持链式调用
     */
    SqliteDelete& or_where(const std::string& name, const std::string& op, double value);
    
    /**
     * @brief 添加OR过滤条件（便捷方法）
     * @param name 字段名
     * @param op 操作符
     * @param value 字符串值
     * @return SqliteDelete对象的引用，支持链式调用
     */
    SqliteDelete& or_where(const std::string& name, const std::string& op, const std::string& value);
    
    /**
     * @brief 生成DELETE SQL语句
     * @return 完整的DELETE SQL语句
     */
    std::string to_sql() const;
    
    /**
     * @brief 执行DELETE操作
     * @param conn SQLite连接对象
     * @return 执行是否成功
     */
    bool execute(const SqliteConnection& conn) const;
};
