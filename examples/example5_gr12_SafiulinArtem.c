#include <stdio.h>
#include <sqlite3.h>

int main() {
    sqlite3 *db;
    sqlite3_stmt *stmt;

    sqlite3_open("test.db", &db);

    const char *sql = "INSERT INTO test(name) VALUES(?);";

    sqlite3_prepare_v2(db, sql, -1, &stmt, 0);

    sqlite3_bind_text(stmt, 1, "PreparedName", -1, SQLITE_STATIC);

    sqlite3_step(stmt);

    printf("Добавлено через prepare\n");

    sqlite3_finalize(stmt);
    sqlite3_close(db);

    return 0;
}
