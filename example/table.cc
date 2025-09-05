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
    table
        .add_field("id", SqliteField::INT, SqliteField::IS_PRIMARY | SqliteField::IS_NOT_NULL)
        .add_field("name", SqliteField::TEXT, SqliteField::IS_NOT_NULL| SqliteField::IS_UNIQUE| SqliteField::IS_INDEX)
        .add_field("age", SqliteField::INT)
        .add_field("phone", SqliteField::TEXT)
        .add_field("email", SqliteField::TEXT);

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
