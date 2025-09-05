#include "es_sqlite/SqliteUpdate.h"
#include "es_sqlite/SqliteDelete.h"
#include <iostream>

int main() {
    // Test SqliteUpdate with convenient where methods
    SqliteUpdate update("users");
    update.set("name", "John Doe")
          .set("age", 30)
          .and_where("id", "=", 1)
          .and_where("status", "!=", "deleted")
          .or_where("email", "LIKE", "%example.com");
    
    std::cout << "UPDATE with convenient where methods: " << update.to_sql() << std::endl;
    
    // Test SqliteDelete with convenient where methods
    SqliteDelete del("products");
    del.and_where("category", "=", "Electronics")
       .and_where("price", ">", 500.0)
       .or_where("name", "LIKE", "%Laptop%");
    
    std::cout << "DELETE with convenient where methods: " << del.to_sql() << std::endl;
    
    // Test with different data types
    SqliteUpdate update2("orders");
    update2.set("status", "completed")
           .and_where("order_id", "=", 12345)
           .and_where("total_amount", ">=", 99.99)
           .or_where("customer_name", "=", "Alice Smith");
    
    std::cout << "UPDATE with mixed data types: " << update2.to_sql() << std::endl;
    
    return 0;
}
