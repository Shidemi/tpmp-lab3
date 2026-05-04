#include <stdio.h>
#include <sqlite3.h>

int main() {
    sqlite3 *db;

    if(sqlite3_open("test.db", &db)) {
        printf("Ошибка открытия БД\n");
        return 1;
    }

    printf("БД открыта успешно\n");

    sqlite3_close(db);
    return 0;
}
