#pragma once

#include <string>

class SqliteField {
public:
    /**
     * @brief 字段类型枚举
     */
    enum field_type {
        INT,     ///< 整数类型
        FLOAT,   ///< 浮点数类型  
        TEXT,    ///< 文本类型
        BLOB     ///< 二进制类型
    };
    
    /**
     * @brief 字段标志位枚举
     */
    enum field_flags {
        IS_INDEX = 1 << 0,    ///< 索引字段
        IS_PRIMARY = 1 << 1,  ///< 主键字段
        IS_UNIQUE = 1 << 2,   ///< 唯一字段
        IS_NOT_NULL = 1 << 3  ///< 非空字段
    };

private:
    std::string m_name;  ///< 字段名
    int m_type;          ///< 字段类型
    int m_flags;         ///< 字段标志位

public:
    /**
     * @brief 默认构造函数
     */
    SqliteField();
    
    /**
     * @brief 构造函数
     * @param name 字段名
     * @param type 字段类型
     * @param flags 字段标志位，默认为0
     */
    SqliteField(const std::string& name, int type, int flags = 0);

    /**
     * @brief 设置字段类型和标志位
     * @param type 字段类型
     * @param flags 字段标志位，默认为0
     */
    void set(int type, int flags=0);
    
    /**
     * @brief 获取字段名
     * @return 字段名字符串
     */
    const std::string& get_name() const;
    
    /**
     * @brief 获取字段类型
     * @return 字段类型枚举值
     */
    int get_type() const;
    
    /**
     * @brief 获取字段标志位
     * @return 字段标志位
     */
    int get_flags() const;
    
    /**
     * @brief 检查是否包含特定标志
     * @param flag 要检查的标志位
     * @return 如果包含该标志则返回true，否则返回false
     */
    bool has_flag(int flag) const;
    
    /**
     * @brief 设置字段名
     * @param name 要设置的字段名
     * @return 字段对象本身，用于链式调用
     */
    SqliteField& set_name(const std::string &name);
    
    /**
     * @brief 设置字段标志位
     * @param flag 要设置的标志位
     * @return 字段对象本身，用于链式调用
     */
    SqliteField&  set_flag(int flag);
    
    /**
     * @brief 清除字段标志位
     * @param flag 要清除的标志位
     */
    void clear_flag(int flag);
    
    /**
     * @brief 将字段类型转换为SQLite类型字符串
     * @return SQLite类型字符串
     */
    std::string to_sql_type() const;
    
    /**
     * @brief 将字段转换为SQL语句片段
     * @return SQL字段定义字符串
     */
    std::string to_sql() const;
};
