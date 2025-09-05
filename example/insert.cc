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

    struct { 
        std::string name; 
        int age; 
    } data[] = {
        {"张三", 18},
        {"王五", 20},
        {"赵六", 25},
        {"钱七", 30},
        {"孙八", 35},
        {"周九", 40},
        {"吴十", 45}
    };

    SqliteCreateTable table("test");
    SqliteInsert insert("test");
    for (auto &d : data)
    {
        insert["name"] = d.name;
        insert["age"] = d.age;
        insert.execute(conn);
    };
    
    return 0;
}
