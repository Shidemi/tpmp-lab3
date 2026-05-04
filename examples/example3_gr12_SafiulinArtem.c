#include <stdio.h>
#include <sqlite3.h>

int main() {
    sqlite3 *db;
    char *err_msg = 0;

    int rc = sqlite3_open("test.db", &db);

    if (rc != SQLITE_OK) {
        printf("Ошибка открытия БД\n");
        return 1;
    }

    char *sql = "INSERT INTO test (name) VALUES ('Artem');";

    rc = sqlite3_exec(db, sql, 0, 0, &err_msg);

    if (rc != SQLITE_OK) {
        printf("Ошибка INSERT: %s\n", err_msg);
        sqlite3_free(err_msg);
    } else {
        printf("Данные добавлены\n");
    }

    sqlite3_close(db);
    return 0;
}
