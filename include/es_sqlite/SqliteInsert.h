#pragma once

#include "es_sqlite/SqliteValue.h"
#include "es_sqlite/SqliteConnection.h"
#include <string>
#include <map>
#include <utility>

class SqliteInsert {
private:
    std::string m_table_name;
    std::map<std::string, SqliteValue> m_values;
    
public:
    /**
     * @brief 构造函数，指定要插入数据的表名
     * @param table_name 表名
     */
    SqliteInsert(const std::string& table_name);
    
    /**
     * @brief 添加一个SqliteValue对象到插入语句中
     * @param value 要添加的SqliteValue对象
     */
    void add(const SqliteValue& value);
    
    /**
     * @brief 设置整数值
     * @param name 字段名
     * @param value 整数值
     * @return SqliteInsert& 当前对象的引用，支持链式调用
     */
    SqliteInsert& set(const std::string& name, int value);
    
    /**
     * @brief 设置浮点数值
     * @param name 字段名
     * @param value 浮点数值
     * @return SqliteInsert& 当前对象的引用，支持链式调用
     */
    SqliteInsert& set(const std::string& name, double value);
    
    /**
     * @brief 设置文本值
     * @param name 字段名
     * @param value 文本值
     * @return SqliteInsert& 当前对象的引用，支持链式调用
     */
    SqliteInsert& set(const std::string& name, const std::string& value);
    
    /**
     * @brief 设置BLOB值
     * @param name 字段名
     * @param buffer BLOB数据
     * @return SqliteInsert& 当前对象的引用，支持链式调用
     */
    SqliteInsert& set_blob(const std::string& name, const std::string& buffer);

    SqliteValue& operator[](const std::string& name);
    
    /**
     * @brief 生成INSERT SQL语句
     * @return 完整的INSERT SQL语句
     */
    const std::string to_sql() const;
    
    /**
     * @brief 执行INSERT语句
     * @param conn 数据库连接对象
     * @return true 执行成功，false 执行失败
     */
    bool execute(SqliteConnection& conn) const;
};
