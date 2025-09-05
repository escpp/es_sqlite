#pragma once

#include <sqlite3.h>
#include <string>

class SqliteValue {
private:
    int m_type = SQLITE_NULL;
    std::string m_name;
    std::string m_value;

public:
    SqliteValue();
    SqliteValue(const std::string &name);
    SqliteValue(int type, const std::string& name, const std::string& value);
    
    // 便捷构造函数
    SqliteValue(const std::string& name, int value);
    SqliteValue(const std::string& name, double value);
    SqliteValue(const std::string& name, const std::string& value);

    // 类型检查方法
    bool is_int() const;
    bool is_double() const;
    bool is_text() const;
    bool is_blob() const;
    bool is_null() const;

    // 获取值的方法
    int get_int() const;
    double get_double() const;
    const std::string& get_text() const;
    const std::string& get_string() const;
    int get_type() const;
    const std::string& get_name() const;

    // 赋值运算符重载
    bool operator=(int value);
    bool operator=(const double &value);
    bool operator=(const std::string &value);

    // 转换为字符串（向后兼容）
    operator std::string() const;

    static const SqliteValue& get_empty_instance();
};
