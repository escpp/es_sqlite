#include <iostream>
#include "es_sqlite/es_sqlite.h"

int main() {
    // 创建用户表定义
    SqliteCreateTable user_table("users");
    user_table
        .add(SqliteField("id", SqliteField::INT, SqliteField::IS_PRIMARY | SqliteField::IS_NOT_NULL))
        .add(SqliteField("name", SqliteField::TEXT, SqliteField::IS_NOT_NULL))
        .add(SqliteField("age", SqliteField::INT))
        .add(SqliteField("email", SqliteField::TEXT, SqliteField::IS_UNIQUE))
        .add(SqliteField("salary", SqliteField::DOUBLE))
        .add(SqliteField("avatar", SqliteField::BLOB));
    
    std::cout << "=== 用户表创建SQL ===\n";
    std::cout << user_table.to_sql() << std::endl;
    
    // 创建产品表定义
    SqliteCreateTable product_table("products");
    product_table
        .add(SqliteField("product_id", SqliteField::INT, SqliteField::IS_PRIMARY | SqliteField::IS_NOT_NULL))
        .add(SqliteField("product_name", SqliteField::TEXT, SqliteField::IS_NOT_NULL))
        .add(SqliteField("price", SqliteField::DOUBLE, SqliteField::IS_NOT_NULL))
        .add(SqliteField("description", SqliteField::TEXT))
        .add(SqliteField("stock", SqliteField::INT, SqliteField::IS_NOT_NULL));
    
    std::cout << "\n=== 产品表创建SQL ===\n";
    std::cout << product_table.to_sql() << std::endl;

    return 0;
}
