#pragma once

#include <string>
#include <map>
#include "SqliteField.h"
#include "SqliteConnection.h"

class SqliteCreateTable {
private:
    std::string m_table_name; ///< 表名
    std::map<std::string, SqliteField> m_fields; ///< 字段名到字段对象的映射

public:
    SqliteCreateTable() = delete;

    /**
     * @brief 
     */
    SqliteCreateTable(const std::string &table_name);

    /**
     * @brief 添加字段到表定义
     * @param field 要添加的字段对象
     * @return 返回自身的引用，支持链式调用
     */
    SqliteCreateTable& add(const SqliteField& field);

    /**
     * @brief 添加字段到表定义（便捷方法）
     * @param name 字段名
     * @param type 字段类型
     * @param flags 字段标志位，默认为0
     * @return 返回自身的引用，支持链式调用
     */
    SqliteCreateTable& add_field(const std::string& name, int type, int flags = 0);
    
    /**
     * @brief 生成CREATE TABLE SQL语句
     * @return CREATE TABLE SQL语句
     */
    std::string to_sql(void) const;
    
    /**
     * @brief 执行CREATE TABLE语句
     * @param conn 数据库连接对象
     * @return true 执行成功，false 执行失败
     */
    bool execute(SqliteConnection& conn) const;
};
