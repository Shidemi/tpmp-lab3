#include <stdio.h>
#include <stdlib.h>
#include <sqlite3.h>

sqlite3 *db;

// ===== CALLBACK ДЛЯ ВЫВОДА =====
int callback(void *NotUsed, int argc, char **argv, char **azColName){
    for(int i = 0; i < argc; i++) {
        printf("%s = %s\n", azColName[i], argv[i] ? argv[i] : "NULL");
    }
    printf("\n");
    return 0;
}

// ===== МЕНЮ =====
void menu() {
    printf("\n=== MENU ===\n");
    printf("1. Поиск по фамилии\n");
    printf("2. Добавить запись\n");
    printf("3. Удалить запись по id\n");
    printf("4. Транзакция\n");
    printf("0. Выход\n");
}

// ===== SELECT =====
void select_data() {
    char lastname[50];

    printf("Введите часть фамилии: ");
    scanf("%s", lastname);

    char sql[200];
    sprintf(sql, "SELECT id, lastname, firstname FROM scientist WHERE lastname LIKE '%%%s%%';", lastname);

    char *err = 0;
    sqlite3_exec(db, sql, callback, 0, &err);
}

// ===== INSERT =====
void insert_data() {
    sqlite3_stmt *stmt;

    char lastname[50], firstname[50];

    printf("Введите фамилию: ");
    scanf("%s", lastname);

    printf("Введите имя: ");
    scanf("%s", firstname);

    const char *sql = "INSERT INTO scientist(lastname, firstname) VALUES(?, ?)";

    sqlite3_prepare_v2(db, sql, -1, &stmt, 0);

    sqlite3_bind_text(stmt, 1, lastname, -1, SQLITE_STATIC);
    sqlite3_bind_text(stmt, 2, firstname, -1, SQLITE_STATIC);

    sqlite3_step(stmt);
    sqlite3_finalize(stmt);

    printf("Добавлено\n");
}

// ===== DELETE =====
void delete_data() {
    int id;

    printf("Введите id: ");
    scanf("%d", &id);

    char sql[100];
    sprintf(sql, "DELETE FROM scientist WHERE id=%d;", id);

    char *err = 0;
    sqlite3_exec(db, sql, 0, 0, &err);

    printf("Удалено\n");
}

// ===== TRANSACTION =====
void transaction() {
    char *err = 0;

    sqlite3_exec(db, "BEGIN;", 0, 0, &err);
    sqlite3_exec(db, "INSERT INTO scientist(lastname) VALUES('TX1');", 0, 0, &err);
    sqlite3_exec(db, "INSERT INTO scientist(lastname) VALUES('TX2');", 0, 0, &err);
    sqlite3_exec(db, "COMMIT;", 0, 0, &err);

    printf("Транзакция выполнена\n");
}

// ===== MAIN =====
int main() {
    int choice;

    if (sqlite3_open("lab3.db", &db)) {
        printf("Ошибка подключения к БД\n");
        return 1;
    }

    do {
        menu();
        scanf("%d", &choice);

        switch(choice) {
            case 1:
                select_data();
                break;
            case 2:
                insert_data();
                break;
            case 3:
                delete_data();
                break;
            case 4:
                transaction();
                break;
        }

    } while(choice != 0);

    sqlite3_close(db);
    return 0;
}
