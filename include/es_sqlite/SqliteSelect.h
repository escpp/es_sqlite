#pragma once

#include "es_sqlite/SqliteFilter.h"
#include "es_sqlite/SqliteConnection.h"
#include "es_sqlite/SqliteResult.h"
#include <string>
#include <vector>

class SqliteSelect {
private:
    std::string m_table_name;
    std::vector<std::string> m_columns;
    std::vector<SqliteFilter> m_and_filters;
    std::vector<SqliteFilter> m_or_filters;
    std::string m_order_by;
    std::string m_limit;
    bool m_get_all;
    
public:
    /**
     * @brief 构造函数，指定要查询的表名
     * @param table_name 表名
     */
    SqliteSelect(const std::string& table_name);
    
    /**
     * @brief 添加要查询的列
     * @param column 列名，如果为"*"则查询所有列
     * @return SqliteSelect对象的引用，支持链式调用
     */
    SqliteSelect& get(const std::string& column);
    
    /**
     * @brief 添加AND过滤条件
     * @param filter 过滤条件
     * @return SqliteSelect对象的引用，支持链式调用
     */
    SqliteSelect& and_where(const SqliteFilter& filter);
    
    /**
     * @brief 添加AND过滤条件（便捷方法）
     * @param name 字段名
     * @param op 操作符
     * @param value 整数值
     * @return SqliteSelect对象的引用，支持链式调用
     */
    SqliteSelect& and_where(const std::string& name, const std::string& op, int value);
    
    /**
     * @brief 添加AND过滤条件（便捷方法）
     * @param name 字段名
     * @param op 操作符
     * @param value 浮点数值
     * @return SqliteSelect对象的引用，支持链式调用
     */
    SqliteSelect& and_where(const std::string& name, const std::string& op, double value);
    
    /**
     * @brief 添加AND过滤条件（便捷方法）
     * @param name 字段名
     * @param op 操作符
     * @param value 字符串值
     * @return SqliteSelect对象的引用，支持链式调用
     */
    SqliteSelect& and_where(const std::string& name, const std::string& op, const std::string& value);
    
    /**
     * @brief 添加OR过滤条件
     * @param filter 过滤条件
     * @return SqliteSelect对象的引用，支持链式调用
     */
    SqliteSelect& or_where(const SqliteFilter& filter);
    
    /**
     * @brief 添加OR过滤条件（便捷方法）
     * @param name 字段名
     * @param op 操作符
     * @param value 整数值
     * @return SqliteSelect对象的引用，支持链式调用
     */
    SqliteSelect& or_where(const std::string& name, const std::string& op, int value);
    
    /**
     * @brief 添加OR过滤条件（便捷方法）
     * @param name 字段名
     * @param op 操作符
     * @param value 浮点数值
     * @return SqliteSelect对象的引用，支持链式调用
     */
    SqliteSelect& or_where(const std::string& name, const std::string& op, double value);
    
    /**
     * @brief 添加OR过滤条件（便捷方法）
     * @param name 字段名
     * @param op 操作符
     * @param value 字符串值
     * @return SqliteSelect对象的引用，支持链式调用
     */
    SqliteSelect& or_where(const std::string& name, const std::string& op, const std::string& value);
    
    /**
     * @brief 设置排序条件
     * @param order_by 排序条件，如 "name ASC"
     * @return SqliteSelect对象的引用，支持链式调用
     */
    SqliteSelect& order_by(const std::string& order_by);
    
    /**
     * @brief 设置限制条件
     * @param limit 限制数量，如 "10"
     * @return SqliteSelect对象的引用，支持链式调用
     */
    SqliteSelect& limit(const std::string& limit);
    
    /**
     * @brief 生成SELECT SQL语句
     * @return 完整的SELECT SQL语句
     */
    std::string to_sql() const;
    
    /**
     * @brief 执行SELECT查询操作
     * @param conn SQLite连接对象
     * @param result 查询结果对象
     * @return 查询是否成功
     */
    bool query(const SqliteConnection& conn, SqliteResult& result) const;
};
