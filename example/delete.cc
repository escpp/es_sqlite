#include <iostream>
#include "es_sqlite/es_sqlite.h"

int main(int argc, char *argv[])
{
    SqliteConnection conn("database.db");
    if (!conn.is_connected())
    {
        std::cout << "open database failed" << std::endl;
        return 0;
    }

    // 删除
    SqliteDelete delete_("test");
    delete_.and_where(SqliteFilter("age", "=", "18"));

    bool ret = delete_.execute(conn);
    if (ret) {
        std::cout << "delete success" << std::endl;
    } else {
        std::cout << "delete failed" << std::endl;
    }
    
    return 0;
}
