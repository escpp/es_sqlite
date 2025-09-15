#include "es_sqlite/es_sqlite.h"
#include <iostream>

int main(int argc, char *argv[])
{
    SqliteConnection conn("database.db");
    if (!conn.is_connected())
    {
        std::cout << "open database failed" << std::endl;
        return 0;
    }

    // 创建表
    SqliteTable table("test");

    // 构造表字段
    table["id"    ].set(SqliteField::INT , SqliteField::IS_PRIMARY | SqliteField::IS_NOT_NULL                       );
    table["name"  ].set(SqliteField::TEXT, SqliteField::IS_NOT_NULL | SqliteField::IS_UNIQUE | SqliteField::IS_INDEX);
    table["age"   ].set(SqliteField::INT                                                                            );
    table["phone" ].set(SqliteField::TEXT                                                                           );
    table["email" ].set(SqliteField::TEXT                                                                           );

    std::cout << table.to_sql() << std::endl;
    // 执行创建表
    bool ret = table.create(conn);
    if (ret)
    {
        std::cout << "create table success" << std::endl;
    }
    else
    {
        std::cout << "create table failed" << std::endl;
    }

    return 0;
}
