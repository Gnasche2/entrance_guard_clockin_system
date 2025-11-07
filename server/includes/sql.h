/*===============================================
*   文件名称：sql.h
*   创 建 者：     
*   创建日期：2025年10月30日
*   描    述：
================================================*/
#ifndef _SQL_H_
#define _SQL_H_
#include <stdio.h>
#include <sqlite3.h>

typedef struct sqlForm {
    int num;
}SQLDATA;

// 打开/创建数据库
int openDB(sqlite3 **, char *);

// 打开/创建表
int createTable(sqlite3 **, char *);

// 查询表
int searchTable(sqlite3 **, char *, int (*cb)(void *, int, char **, char **), void *); 

// 插入数据
int insertData(sqlite3 **, char *);

// 查询回调函数
int DBCallback(void *, int, char **, char **);

// 关闭数据库
int closeDB(sqlite3 **);
#endif
