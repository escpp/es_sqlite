#pragma once

#include <string>
#include <map>
#include "SqliteField.h"
#include "SqliteConnection.h"

class SqliteTable {
private:
    std::string m_table_name; ///< 表名
    std::map<std::string, SqliteField> m_fields; ///< 字段名到字段对象的映射
    std::map<std::string, int> m_fields_order; ///< 字段名到字段顺序的映射

public:
    SqliteTable() = delete;

    /**
     * @brief 
     */
    SqliteTable(const std::string &table_name);

    /**
     * @brief 获取表名
     * @return 返回表名
     */
    const std::string& get_name(void) const;

    /**
     * @brief 添加字段到表定义
     * @param field 要添加的字段对象
     * @return 返回自身的引用，支持链式调用
     */
    SqliteTable& add(const SqliteField& field);

    /**
     * @brief 添加字段到表定义（便捷方法）
     * @param name 字段名
     * @param type 字段类型
     * @param flags 字段标志位，默认为0
     * @return 返回自身的引用，支持链式调用
     */
    SqliteTable& add_field(const std::string& name, int type, int flags = 0);

    /**
     * @brief 获取字段对象,如果字段不存在则创建
     * @param name 字段名
     * @return 字段对象引用
     */
    SqliteField& operator[](const std::string& name);
    
    /**
     * @brief 生成CREATE TABLE SQL语句
     * @return CREATE TABLE SQL语句
     */
    std::string to_sql(void) const;

    /**
     * @brief 判断表是否存在
     * @param conn 数据库连接对象
     * @return true 表存在，false 表不存在
     */
    bool is_exists(const SqliteConnection& conn) const;
    
    /**
     * @brief 执行CREATE TABLE IF NOT EXISTS 语句
     * @param conn 数据库连接对象
     * @return true 执行成功，false 执行失败
     */
    bool create(const SqliteConnection& conn) const;

    /**
     * @brief 执行DROP TABLE IF EXISTS 语句
     * @param conn 数据库连接对象
     * @return true 执行成功，false 执行失败
     */
    bool drop(const SqliteConnection& conn) const;
};
