#pragma once
#include <sqlite3.h>
#include <string>
#include <stdexcept>
#include <mutex>

#include "es_sqlite/SqliteResult.h"

class SqliteConnection {
private:
    sqlite3* m_db;
    bool m_connected;
    std::mutex m_mutex;

public:
    /**
     * @brief 构造函数，打开数据库连接
     * @param path 数据库文件路径
     */
    SqliteConnection(const std::string& path);

    /**
     * @brief 析构函数，关闭数据库连接
     */
    ~SqliteConnection();

    /**
     * @brief 执行非查询SQL语句（INSERT/UPDATE/DELETE/CREATE）
     * @param sql SQL语句
     * @return true 执行成功， false 执行失败
     */
    bool execute(const std::string& sql) const;

    /**
     * @brief 执行查询SQL语句（SELECT）
     * @param sql SQL语句
     * @param result 存储查询结果
     * @return true 执行成功， false 执行失败
     */
    bool query(const std::string& sql, SqliteResult& result) const;

    /**
     * @brief 开始事务
     * @return 开始事务是否成功
     */
    bool begin_transaction();

    /**
     * @brief 提交事务
     * @return 提交事务是否成功
     */
    bool commit();

    /**
     * @brief 回滚事务
     * @return 回滚事务是否成功
     */
    bool rollback();

    /**
     * @brief 检查是否已连接
     * @return 连接状态
     */
    bool is_connected() const;

private:
    bool exec_select(const std::string& sql, SqliteResult& result) const;
    bool exec_non_query(const std::string& sql) const;
};
