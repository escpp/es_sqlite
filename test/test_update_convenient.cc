#include "es_sqlite/SqliteUpdate.h"
#include "es_sqlite/SqliteFilter.h"
#include <iostream>

int main() {
    // 测试SqliteUpdate类的便捷set方法
    SqliteUpdate update("users");
    
    // 使用便捷set方法进行链式调用
    std::string sql = update
        .set("name", "John Doe")
        .set("age", 30)
        .set("email", "john@example.com")
        .and_where(SqliteFilter("id", "=", 1))
        .to_sql();
    
    std::cout << "Generated SQL with convenient set methods: " << sql << std::endl;
    
    // 测试浮点数
    SqliteUpdate update2("products");
    std::string sql2 = update2
        .set("name", "Laptop")
        .set("price", 999.99)
        .set("category", "Electronics")
        .to_sql();
    
    std::cout << "Generated SQL 2 with convenient set methods: " << sql2 << std::endl;
    
    return 0;
}
