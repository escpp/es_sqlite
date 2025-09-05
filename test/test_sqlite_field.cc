#include <iostream>
#include "es_sqlite/es_sqlite.h"

int main() {
    // 测试基本字段创建
    SqliteField id_field("id", SqliteField::INT, SqliteField::IS_PRIMARY | SqliteField::IS_NOT_NULL);
    SqliteField name_field("name", SqliteField::TEXT, SqliteField::IS_NOT_NULL);
    SqliteField age_field("age", SqliteField::INT);
    SqliteField salary_field("salary", SqliteField::DOUBLE);
    SqliteField avatar_field("avatar", SqliteField::BLOB);
    
    std::cout << "=== 字段信息测试 ===\n";
    std::cout << "id字段: " << id_field.to_sql() << std::endl;
    std::cout << "name字段: " << name_field.to_sql() << std::endl;
    std::cout << "age字段: " << age_field.to_sql() << std::endl;
    std::cout << "salary字段: " << salary_field.to_sql() << std::endl;
    std::cout << "avatar字段: " << avatar_field.to_sql() << std::endl;
    
    std::cout << "\n=== 标志位操作测试 ===\n";
    std::cout << "id字段是主键: " << id_field.has_flag(SqliteField::IS_PRIMARY) << std::endl;
    std::cout << "id字段是唯一: " << id_field.has_flag(SqliteField::IS_UNIQUE) << std::endl;
    std::cout << "name字段非空: " << name_field.has_flag(SqliteField::IS_NOT_NULL) << std::endl;
    
    // 测试动态修改标志位
    age_field.set_flag(SqliteField::IS_NOT_NULL);
    std::cout << "age字段设置NOT_NULL后: " << age_field.to_sql() << std::endl;
    
    age_field.clear_flag(SqliteField::IS_NOT_NULL);
    std::cout << "age字段清除NOT_NULL后: " << age_field.to_sql() << std::endl;
    
    // 测试类型转换
    std::cout << "\n=== 类型转换测试 ===\n";
    std::cout << "INT类型SQL: " << id_field.to_sql_type() << std::endl;
    std::cout << "DOUBLE类型SQL: " << salary_field.to_sql_type() << std::endl;
    std::cout << "TEXT类型SQL: " << name_field.to_sql_type() << std::endl;
    std::cout << "BLOB类型SQL: " << avatar_field.to_sql_type() << std::endl;
    
    return 0;
}
