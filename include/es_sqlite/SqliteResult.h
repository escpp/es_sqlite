#pragma once

#include "es_sqlite/SqliteRow.h"
#include <map>
#include <vector>
#include <string>

class SqliteResult {
private:
    std::map<int, SqliteRow> m_result;
    std::vector<std::string> m_column_names;
    int m_total_rows;

public:
    SqliteResult();

    /**
     * @brief 返回查询结果的总行数
     * @return 结果行数
     */
    int get_total() const;

    /**
     * @brief 获取指定行和列名的 SqliteValue 对象
     * @param row 行索引（从0开始）
     * @return SqliteRow 对象，如果索引无效返回空对象
     */
    const SqliteRow& operator[](int row) const;

    /**
     * @brief 获取指定行和列名的 SqliteValue 对象
     * @param row 行索引（从0开始）
     * @param column_name 列名
     * @return SqliteValue 对象，如果索引或列名无效返回空对象
     */
    const SqliteValue& get_field(int row, const std::string& column_name) const;

    /**
     * @brief 获取指定行的 SqliteRow 对象
     * @param row 行索引（从0开始）
     * @return SqliteRow 对象，如果索引无效返回空对象
     */
    const SqliteRow& get_row(int row) const;

    /**
     * @brief 获取列名列表
     * @return 列名向量
     */
    const std::vector<std::string>& get_column_names() const;

    std::string to_json() const;

    // 仅供SqliteConnection使用的友元方法
    friend class SqliteConnection;
    
    void clear();
    void set_column_names(const std::vector<std::string>& column_names);
    void add_row(int row_index, const SqliteRow& row);
};
