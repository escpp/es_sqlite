#include "es_sqlite/SqliteInsert.h"
#include <iostream>

int main() {
    // 测试SqliteInsert类的链式调用功能
    SqliteInsert insert("users");
    
    // 使用链式调用设置多个字段
    std::string sql = insert
        .set("name", "John Doe")
        .set("age", 30)
        .set("email", "john@example.com")
        .to_sql();
    
    std::cout << "Generated SQL with chaining: " << sql << std::endl;
    
    // 测试另一个表的链式调用
    SqliteInsert product_insert("products");
    std::string sql2 = product_insert
        .set("name", "Laptop")
        .set("price", 999.99)
        .set("category", "Electronics")
        .to_sql();
    
    std::cout << "Generated SQL 2 with chaining: " << sql2 << std::endl;
    
    return 0;
}
