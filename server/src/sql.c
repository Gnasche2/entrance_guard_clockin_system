/*===============================================
 *   文件名称：sql.c
 *   创 建 者：     
 *   创建日期：2025年10月30日
 *   描    述：
 ================================================*/
#include "sql.h"
#include "global.h"

int openDB(sqlite3 **db, char *DBname) {
    if(SQLITE_OK != sqlite3_open(DBname, db)) {
        fprintf(stderr, "sqlite3_open err: %s", sqlite3_errmsg(*db));
        return -1;
    }
    return 0;
}

int createTable(sqlite3 **db, char *sql) {
    pthread_mutex_lock(&db_mutex);  // 🔒 加锁，防止其他线程同时访问
    char *err;
    if(SQLITE_OK != sqlite3_exec(*db, sql, NULL, NULL, &err)) {
        fprintf(stderr, "sqlite3_exec_create: %s\n", err);
        pthread_mutex_unlock(&db_mutex);  // 🔓 解锁
        return -1;
    }
    pthread_mutex_unlock(&db_mutex);  // 🔓 解锁
    return 0;
}

int searchTable(sqlite3 **db, char *sql, int (*cb)(void *, int, char **, char **), void *arg) {
    char *err;
    if(SQLITE_OK != sqlite3_exec(*db, sql, cb, arg, &err)) {
        fprintf(stderr, "sqlite3_exec_search: %s\n", err);
        return -1;
    }
    return 0;
}

int insertData(sqlite3 **db, char *sql) {
    pthread_mutex_lock(&db_mutex);  // 🔒 加锁，防止其他线程同时访问
    char *err;
    if(SQLITE_OK != sqlite3_exec(*db, sql, NULL, NULL, &err)) {
        fprintf(stderr, "sqlite3_exec_inster: %s\n", err);
        pthread_mutex_unlock(&db_mutex);  // 🔓 解锁
        return -1;
    }
    pthread_mutex_unlock(&db_mutex);  // 🔓 解锁
    return 0;
}

int DBCallback(void *arg, int argc, char **item_value, char **item_name) {
    SQLDATA *sql_data = (SQLDATA *)arg;
    sql_data->num++;
    // 数据查询&插入成功 执行查询成功逻辑 查询条件为用户id
    printf("item: |");

    for (int i = 0; i < argc; i++)
    {
        printf("%s: %s|", item_name[i], item_value[i] ? item_value[i] : "NULL");
    }
    puts("");
    return 0;
}

int closeDB(sqlite3 **db) {
    sqlite3_close(*db);
}

