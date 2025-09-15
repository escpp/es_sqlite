#include "es_sqlite/es_sqlite.h"

using namespace es_sqlite;

int main(int argc, char **argv) {
    SqliteConnection &con = SqliteInstance::GetConnection("example.db");

    SqliteTable table("test");

    table["id"].set(SqliteField::INT, SqliteField::IS_PRIMARY);
    table["name"].set(SqliteField::TEXT);
    table.create(con);

    SqliteInsert insert(table.get_name());
    insert["id"] = 1;
    insert["name"] = "test";
    insert.execute(con);

    return 0;
}