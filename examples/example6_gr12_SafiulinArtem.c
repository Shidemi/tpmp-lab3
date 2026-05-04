#include <stdio.h>
#include <sqlite3.h>

int main() {
    sqlite3 *db;
    char *err = 0;

    sqlite3_open("test.db", &db);

    sqlite3_exec(db, "BEGIN TRANSACTION;", 0, 0, &err);

    sqlite3_exec(db, "INSERT INTO test(name) VALUES('TX1');", 0, 0, &err);
    sqlite3_exec(db, "INSERT INTO test(name) VALUES('TX2');", 0, 0, &err);

    sqlite3_exec(db, "COMMIT;", 0, 0, &err);

    printf("Транзакция выполнена\n");

    sqlite3_close(db);
    return 0;
}
