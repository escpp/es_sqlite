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

    // 查询
    SqliteSelect select("test");
    SqliteResult result;

    select.get("*");
    
    bool ret = select.query(conn, result);
    std::cout << result.to_json() << std::endl;

    return 0;
}
