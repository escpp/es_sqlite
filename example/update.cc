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

    // 更新
    SqliteUpdate update("test");

    // 构造更新语句
    update["age"] = 20;
    update["phone"] = "1234567890";
    update["email"] = "1234567890@qq.com";
    update.and_where("name", "=", "张三");

    // 等效构造更新语句
    update
        .set("age", 20)
        .set("phone", "1234567890")
        .set("email", "1234567890@qq.com")
        .and_where("name", "=", "张三");

    // 执行更新语句
    bool ret = update.execute(conn);
    if (ret) {
        std::cout << "update success" << std::endl;
    }
    else
    {
        std::cout << "update failed" << std::endl;
    }

    return 0;
}
