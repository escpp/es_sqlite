#include "es_sqlite/SqliteResult.h"
#include <sstream>

SqliteResult::SqliteResult() : m_total_rows(0) {}

int SqliteResult::get_total() const {
    return m_total_rows;
}

const SqliteRow& SqliteResult::operator[](int row) const {
    if (row < 0 || row >= m_total_rows) {
        return SqliteRow::get_empty_instance();
    }
    
    auto it = m_result.find(row);
    if (it != m_result.end()) {
        return it->second;
    }
    return SqliteRow::get_empty_instance();
}

const SqliteRow& SqliteResult::get_row(int row) const {
    if (row < 0 || row >= m_total_rows) {
        return SqliteRow::get_empty_instance();
    }
    
    auto it = m_result.find(row);
    if (it != m_result.end()) {
        return it->second;
    }
    return SqliteRow::get_empty_instance();
}

const SqliteValue& SqliteResult::get_field(int row, const std::string& column_name) const {
    if (row < 0 || row >= m_total_rows) {
        return SqliteValue::get_empty_instance();
    }
    
    auto row_it = m_result.find(row);
    if (row_it != m_result.end()) {
        return row_it->second.get_field(column_name);
    }

    return SqliteValue::get_empty_instance();
}

const std::vector<std::string>& SqliteResult::get_column_names() const {
    return m_column_names;
}

void SqliteResult::clear() {
    m_result.clear();
    m_column_names.clear();
    m_total_rows = 0;
}

void SqliteResult::set_column_names(const std::vector<std::string>& column_names) {
    m_column_names = column_names;
}

void SqliteResult::add_row(int row_index, const SqliteRow& row) {
    m_result[row_index] = row;
    m_total_rows = std::max(m_total_rows, row_index + 1);
}

std::string SqliteResult::to_json() const {
    if (m_total_rows == 0) {
        return "[]";
    }

    std::ostringstream json;
    json << "[";

    for (int i = 0; i < m_total_rows; i++) {
        auto it = m_result.find(i);
        if (it != m_result.end()) {
            if (i > 0) {
                json << ",";
            }
            json << it->second.to_json();
        }
    }

    json << "]";
    return json.str();
}
