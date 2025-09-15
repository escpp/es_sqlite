#include <iostream>
#include "es_sqlite/es_sqlite.h"

int main() {
    // 创建用户表定义
    SqliteTable users("users");
    users["id"    ].set(SqliteField::INT  , SqliteField::IS_PRIMARY | SqliteField::IS_NOT_NULL);
    users["name"  ].set(SqliteField::TEXT , SqliteField::IS_NOT_NULL                          );
    users["age"   ].set(SqliteField::INT                                                      );
    users["email" ].set(SqliteField::TEXT , SqliteField::IS_UNIQUE                            );
    users["salary"].set(SqliteField::FLOAT                                                    );
    users["avatar"].set(SqliteField::BLOB                                                     );;
    
    std::cout << "=== 用户表创建SQL ===\n";
    std::cout << users.to_sql() << std::endl;
    
    // 创建产品表定义
    SqliteTable products("products");
    products["product_id"  ].set(SqliteField::INT  , SqliteField::IS_PRIMARY | SqliteField::IS_NOT_NULL);
    products["product_name"].set(SqliteField::TEXT , SqliteField::IS_NOT_NULL                          );
    products["price"       ].set(SqliteField::FLOAT, SqliteField::IS_NOT_NULL                          );
    products["description" ].set(SqliteField::TEXT                                                     );
    products["stock"       ].set(SqliteField::INT  , SqliteField::IS_NOT_NULL                          );;

    std::cout << "\n=== 产品表创建SQL ===\n";
    std::cout << products.to_sql() << std::endl;

    return 0;
}
