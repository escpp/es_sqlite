#pragma once

#include "es_sqlite/SqliteValue.h"
#include <map>
#include <string>

class SqliteRow {
private:
    std::map<std::string, SqliteValue> m_fields;

public:
    SqliteRow();

    void add_field(const std::string& name, const SqliteValue& value);
    const SqliteValue& get_field(const std::string& name) const;
    const SqliteValue& operator[](const std::string& name) const;
    const std::map<std::string, SqliteValue>& get_fields() const;
    bool has_field(const std::string& name) const;

    std::string to_json() const;

    static const SqliteRow& get_empty_instance();
};
