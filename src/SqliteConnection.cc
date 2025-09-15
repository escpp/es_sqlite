#include "es_sqlite/SqliteConnection.h"
#include <algorithm>
#include <iostream>
#include <cstring>
#include <memory>

SqliteConnection::SqliteConnection(const std::string &path) : m_db(nullptr), m_connected(false)
{
    std::lock_guard<std::mutex> lock(m_mutex);

    int rc = sqlite3_open(path.c_str(), &m_db);
    if (rc != SQLITE_OK)
    {
        throw std::runtime_error("无法打开数据库: " + std::string(sqlite3_errmsg(m_db)));
    }
    m_connected = true;
}

SqliteConnection::~SqliteConnection()
{
    std::lock_guard<std::mutex> lock(m_mutex);

    if (m_db)
    {
        sqlite3_close(m_db);
        m_db = nullptr;
    }
    m_connected = false;
}

bool SqliteConnection::execute(const std::string &sql) const
{
    std::lock_guard<std::mutex> lock(*(std::mutex*)&m_mutex);
    
    // std::cout << sql << std::endl;
    if (!m_connected || !m_db || sql.empty())
    {
        std::cout << "数据库未连接或SQL语句为空" << std::endl;
        return false;
    }
    return exec_non_query(sql);
}

bool SqliteConnection::query(const std::string &sql, SqliteResult &result) const
{
    std::lock_guard<std::mutex> lock(*(std::mutex*)&m_mutex);
    
    if (!m_connected || !m_db || sql.empty())
    {
        std::cout << "数据库未连接或SQL语句为空" << std::endl;
        return false;
    }

    result.clear();
    return exec_select(sql, result);
}

bool SqliteConnection::begin_transaction()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    
    return exec_non_query("BEGIN TRANSACTION");
}

bool SqliteConnection::commit()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    
    return exec_non_query("COMMIT");
}

bool SqliteConnection::rollback()
{
    std::lock_guard<std::mutex> lock(m_mutex);
    
    return exec_non_query("ROLLBACK");
}

bool SqliteConnection::is_connected() const
{
    return m_connected;
}

bool SqliteConnection::exec_select(const std::string &sql, SqliteResult &result) const
{
    sqlite3_stmt *stmt = nullptr;
    int rc = sqlite3_prepare_v2(m_db, sql.c_str(), -1, &stmt, nullptr);
    if (rc != SQLITE_OK)
    {
        std::cerr << "SQL语句错误: " << sqlite3_errmsg(m_db) << std::endl;
        return false;
    }

    // 获取列信息
    int column_count = sqlite3_column_count(stmt);
    std::vector<std::string> column_names;
    for (int i = 0; i < column_count; i++)
    {
        column_names.push_back(sqlite3_column_name(stmt, i));
    }
    result.set_column_names(column_names);

    // 读取数据
    int row_index = 0;
    while ((rc = sqlite3_step(stmt)) == SQLITE_ROW)
    {
        SqliteRow row;
        for (int i = 0; i < column_count; i++)
        {
            const std::string &column_name = column_names[i];
            int column_type = sqlite3_column_type(stmt, i);
            std::string value_str;

            // 根据列类型获取值
            switch (column_type)
            {
            case SQLITE_INTEGER:
                value_str = std::to_string(sqlite3_column_int64(stmt, i));
                break;
            case SQLITE_FLOAT:
                value_str = std::to_string(sqlite3_column_double(stmt, i));
                break;
            case SQLITE_TEXT:
                value_str = reinterpret_cast<const char *>(sqlite3_column_text(stmt, i));
                break;
            case SQLITE_BLOB:
                // 对于BLOB类型，我们将其转换为十六进制字符串表示
                {
                    const void *blob_data = sqlite3_column_blob(stmt, i);
                    int blob_size = sqlite3_column_bytes(stmt, i);
                    if (blob_data && blob_size > 0)
                    {
                        const unsigned char *bytes = static_cast<const unsigned char *>(blob_data);
                        for (int j = 0; j < blob_size; j++)
                        {
                            char hex[3];
                            snprintf(hex, sizeof(hex), "%02x", bytes[j]);
                            value_str += hex;
                        }
                    }
                }
                break;
            case SQLITE_NULL:
            default:
                value_str = "";
                break;
            }

            SqliteValue value(column_type, column_name, value_str);
            row.add_field(column_name, value);
        }
        result.add_row(row_index++, row);
    }

    sqlite3_finalize(stmt);
    return rc == SQLITE_DONE;
}

bool SqliteConnection::exec_non_query(const std::string &sql) const
{
    char *err_msg = nullptr;
    int rc = sqlite3_exec(m_db, sql.c_str(), nullptr, nullptr, &err_msg);
    if (rc != SQLITE_OK)
    {
        if (err_msg)
        {
            std::cerr << "SQL执行失败: " << err_msg << std::endl;
            sqlite3_free(err_msg);
        }
        return false;
    }
    return true;
}
