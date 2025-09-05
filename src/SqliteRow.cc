#include "es_sqlite/SqliteRow.h"
#include <sstream>
#include <iomanip>

SqliteRow::SqliteRow() = default;

void SqliteRow::add_field(const std::string& name, const SqliteValue& value) {
    m_fields[name] = value;
}

const SqliteValue& SqliteRow::get_field(const std::string& name) const {
    auto it = m_fields.find(name);
    if (it != m_fields.end()) {
        return it->second;
    }
    return SqliteValue::get_empty_instance();
}

const SqliteValue& SqliteRow::operator[](const std::string& name) const {
    auto it = m_fields.find(name);
    if (it != m_fields.end()) {
        return it->second;
    }
    return SqliteValue::get_empty_instance();
}

const std::map<std::string, SqliteValue>& SqliteRow::get_fields() const {
    return m_fields;
}

bool SqliteRow::has_field(const std::string& name) const {
    return m_fields.find(name) != m_fields.end();
}

const SqliteRow& SqliteRow::get_empty_instance() 
{
    static SqliteRow empty_row;
    return empty_row; 
}

std::string SqliteRow::to_json() const {
    if (m_fields.empty()) {
        return "{}";
    }

    std::ostringstream json;
    json << "{";

    bool first = true;
    for (const auto& field_pair : m_fields) {
        const auto& name = field_pair.first;
        const auto& value = field_pair.second;
        
        if (!first) {
            json << ",";
        }
        first = false;

        // 转义字段名
        json << "\"" << name << "\":";

        // 根据值的类型输出不同的格式
        if (value.is_null()) {
            json << "null";
        } else if (value.is_int()) {
            json << value.get_int();
        } else if (value.is_double()) {
            json << value.get_double();
        } else {
            // 转义字符串值
            std::string escaped_value = value.get_string();
            // 简单的转义处理
            size_t pos = 0;
            while ((pos = escaped_value.find('"', pos)) != std::string::npos) {
                escaped_value.replace(pos, 1, "\\\"");
                pos += 2;
            }
            json << "\"" << escaped_value << "\"";
        }
    }

    json << "}";
    return json.str();
}
