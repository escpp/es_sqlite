#include "es_sqlite/SqliteInsert.h"
#include "es_sqlite/SqliteValue.h"
#include <iostream>

int main() {
    // 测试SqliteInsert类
    SqliteInsert insert("users");
    
    // 使用便捷构造函数创建SqliteValue对象
    SqliteValue name_value("name", "John Doe");
    SqliteValue age_value("age", 30);
    SqliteValue email_value("email", "john@example.com");
    
    // 使用add方法添加值
    insert.add(name_value);
    insert.add(age_value);
    insert.add(email_value);
    
    // 生成SQL语句
    std::string sql = insert.to_sql();
    std::cout << "Generated SQL: " << sql << std::endl;
    
    // 测试set方法
    SqliteInsert insert2("products");
    insert2.set("name", "Laptop");
    insert2.set("price", 999.99);
    insert2.set("category", "Electronics");
    
    std::string sql2 = insert2.to_sql();
    std::cout << "Generated SQL 2: " << sql2 << std::endl;
    
    return 0;
}
