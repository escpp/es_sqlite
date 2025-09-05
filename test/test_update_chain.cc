#include <iostream>
#include "es_sqlite/es_sqlite.h"

int main() {
    // 测试链式调用
    SqliteUpdate update("users");
    
    // 使用链式调用设置多个值和条件
    std::string sql = update
        .set(SqliteValue("name", "John Doe"))
        .set(SqliteValue("age", 30))
        .set(SqliteValue("email", "john@example.com"))
        .and_where(SqliteFilter("id", "=", 1))
        .to_sql();
    
    std::cout << "UPDATE SQL with chaining:\n" << sql << std::endl;
    
    return 0;
}
