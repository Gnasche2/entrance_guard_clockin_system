/*===============================================
 *   文件名称：execute_mode.c
 *   创 建 者：     
 *   创建日期：2025年10月29日
 *   描    述：
 ================================================*/
#include <stdio.h>
#include <string.h>

#include "execute_mode.h"
#include "modes.h"
#include "sql.h"

int confirm_mode(MODEINFO *modeInfo, NETCOMMDATA *net_data) {
    int res_status;
    switch(modeInfo->execute_mode) {
        case CONFIRM:
            // 确认身份信息
            puts("确认身份信息");
            res_status = CONFIRM;
            break;
        case REGISTER:
            // 注册身份信息
            puts("注册身份信息");
            res_status = REGISTER;
            break;
        case IDCARD:
            // ID卡识别身份信息
            puts("ID卡识别身份信息");
            res_status = idRecognition(modeInfo);
            break;
        case FACE:
            // 人脸识别身份信息
            puts("人脸识别身份信息");
            res_status = idRecognition(modeInfo);
            break;
        default:
            puts("错误身份信息");
            res_status = ERROR;
            return -1;
    }
    switch(res_status) {
        case CONFIRM:
            net_data->status = CONFIRM;
            modeInfo->status = 'Y';
            strcpy(net_data->msg, "开始确认身份");
            break;
        case REGISTER:
            net_data->status = REGISTER;
            modeInfo->status = 'Y';
            strcpy(net_data->msg, "开始注册身份");
            break;
            case ENTRY_NONE:
            net_data->status = ENTRY_NONE;
            modeInfo->status = 'N';
            strcpy(net_data->msg, "用户信息未录入，无法打卡");
            break;
        case RULE_PASS:
            net_data->status = RULE_PASS;
            strcpy(net_data->msg, "打卡成功，规则校验通过");
            break;
        case RULE_FAIL:
            net_data->status = RULE_FAIL;
            strcpy(net_data->msg, "打卡失败，规则校验不通过");
            break;
        case REPEAT:
            net_data->status = REPEAT;
            strcpy(net_data->msg, "今日已打卡，无需重复打卡");
            break;
        case ERROR:
            net_data->status = ERROR;
            modeInfo->status = 'N';
            strcpy(net_data->msg, "身份信息错误，无法打卡");
            break;
    }
    return 0;
}

int idRecognition(MODEINFO *mode) {
    sqlite3 *db = NULL;
    sqlite3 *db_s = NULL;
    char table_sql[256] = "";

    char DBname_s[32] = "data/user_info_db";
    if(-1 == openDB(&db_s, DBname_s)) {
        closeDB(&db_s);
        return ERROR;
    }
    // 查询用户信息是否存在
    sprintf(table_sql, "select * from user_info_table where id_info = '%s';", mode->id_info);
    SQLDATA sql_data_s; // 回调函数参数
    sql_data_s.num = 0;
    if(-1 == searchTable(&db_s, table_sql, DBCallback, &sql_data_s)) {
        closeDB(&db_s);
        return ERROR;
    }
    printf("查询到数据条数：%d\n", sql_data_s.num);
    closeDB(&db_s);
    // 判断用户信息是否存在
    if(0 >= sql_data_s.num) {
        puts("用户信息不存在，无法打卡");
        return ENTRY_NONE;
    }
    
    // 打开/创建打卡数据库
    char DBname[16] = "data/lock_in_db";
    if(-1 == openDB(&db, DBname)) {
        closeDB(&db);
        return ERROR;
    }

    // 打开/创建打卡成功表
    strcpy(table_sql, "create table if not exists lock_in_table(id_info char(32), lock_in_time char(32), terminal_num char(32));");
    if(-1 == createTable(&db, table_sql)) {
        closeDB(&db);
        return ERROR;
    }

    // 打开/创建打卡失败表
    strcpy(table_sql, "create table if not exists lock_fail_table(id_info char(32), lock_in_time char(32), terminal_num char(32));");
    if(-1 == createTable(&db, table_sql)) {
        closeDB(&db);
        return ERROR;
    }

    // 查询当前用户 当日打卡记录
    char cut_date[16] = "";
    sscanf(mode->cur_time, "%10[^ ]", cut_date); // 提取日期部分

    sprintf(table_sql, "select * from lock_in_table where id_info = '%s' and lock_in_time like '%s%%';", mode->id_info, cut_date);

    SQLDATA sql_data; // 回调函数参数
    sql_data.num = 0;

    if(-1 == searchTable(&db, table_sql, DBCallback, &sql_data)) {
        closeDB(&db);
        return ERROR;
    }
    printf("查询到数据条数：%d\n", sql_data.num);

    // 判断当日是否已打卡
    if(0 >= sql_data.num) {
        // 校验规则校验
        // 设置校验规则，mode->cur_time满足条件存入lock_in_table中
        // 不满足存入lock_fail_table中
        // 校验规则：早上8:00-9:00，下午17:30-18:30之间打卡成功
        if('Y' == ruleCheck(mode)) {
            // 规则校验通过，存入lock_in_table

            sprintf(table_sql, "insert into lock_in_table values('%s','%s', '%s');", mode->id_info, mode->cur_time, mode->terminal_num);
            insertData(&db, table_sql);
            closeDB(&db);
            return RULE_PASS;

        } else {
            // 规则校验不通过，存入lock_fail_table

            sprintf(table_sql, "insert into lock_fail_table values('%s','%s', '%s');", mode->id_info, mode->cur_time, mode->terminal_num);
            insertData(&db, table_sql);
            closeDB(&db);
            return RULE_FAIL;
        }

    } else {
        puts("今日已打卡，无需重复打卡");
        closeDB(&db);
        return REPEAT;
    }
}


// 人脸识别身份信息
// int faceRecognition(MODEINFO *mode) {
//     sqlite3 *db = NULL;
//
//
//     closeDB(&db);
//     return 0;
// }


char ruleCheck(MODEINFO *mode) {
    // 校验规则校验
    int hour = 0, minute = 0;
    sscanf(mode->cur_time, "%*d-%*d-%*d %d:%d:%*d", &hour, &minute);

    // 早上8:00-9:00
    if(hour == 20) {
        return 'Y';
    }
    // 下午17:30-18:30
    if(hour == 17 && minute >= 30) {
        return 'Y';
    }
    if(hour == 18 && minute <= 30) {
        return 'Y';
    }

    return 'N';
}

// 管理员身份确认
int adminConfirm(ACCOUNTINFO *account, NETCOMMDATA *net_data) {
    sqlite3 *db = NULL;
    char DBname[16] = "data/account_db";
    if(-1 == openDB(&db, DBname)) {
        closeDB(&db);
        return ERROR;
    }

    // 打开/创建打卡成功表
    char table_sql[256] = "";
    strcpy(table_sql, "create table if not exists account_table(account_id char(32) primary key, account_pwd char(32), account_level int);");
    if(-1 == createTable(&db, table_sql)) {
        closeDB(&db);
        return ERROR;
    }

    sprintf(table_sql, "select * from account_table where account_id = '%s';", account->admin_id);

    SQLDATA sql_data; // 回调函数参数
    sql_data.num = 0;

    if(-1 == searchTable(&db, table_sql, DBCallback, &sql_data)) {
        closeDB(&db);
        return ERROR;
    }
    printf("查询到数据条数：%d\n", sql_data.num);

    // 判断管理员账户是否存在
    if(0 >= sql_data.num) {
        net_data->status = ADMIN_FAIL;
        strcpy(net_data->msg, "管理员账户不存在，身份确认失败");
        closeDB(&db);
        return ADMIN_FAIL;
    } else {
        // 管理员账户存在，验证密码
        sprintf(table_sql, "select * from account_table where account_id = '%s' and account_pwd = '%s';", account->admin_id, account->admin_pwd);
        sql_data.num = 0;
        if(-1 == searchTable(&db, table_sql, DBCallback, &sql_data)) {
            closeDB(&db);
            return ERROR;
        }
        printf("查询到数据条数：%d\n", sql_data.num);
        if(0 >= sql_data.num) {
            net_data->status = ADMIN_FAIL;
            strcpy(net_data->msg, "管理员密码错误，身份确认失败");
            closeDB(&db);
            return ADMIN_FAIL;
        } else {
            net_data->status = ADMIN_PASS;
            strcpy(net_data->msg, "管理员身份确认成功");
            closeDB(&db);
            return ADMIN_PASS;
        }
    }
}

// 录入用户身份信息
int entryUserInfo(MODEINFO *mode, USERINPUT *user_input, NETCOMMDATA *net_data) {
    sqlite3 *db = NULL;
    char DBname[32] = "data/user_info_db";
    if(-1 == openDB(&db, DBname)) {
        closeDB(&db);
        return ERROR;
    }

    // 打开/创建用户信息表
    char table_sql[256] = "";
    strcpy(table_sql, "create table if not exists user_info_table(id_info char(32) primary key, user_name char(32), department char(32));");
    if(-1 == createTable(&db, table_sql)) {
        closeDB(&db);
        return ERROR;
    }

    // 查询用户信息是否已存在
    sprintf(table_sql, "select * from user_info_table where id_info = '%s';", user_input->id_info);
    SQLDATA sql_data; // 回调函数参数
    sql_data.num = 0;
    if(-1 == searchTable(&db, table_sql, DBCallback, &sql_data)) {
        closeDB(&db);
        return ERROR;
    }
    printf("查询到数据条数：%d\n", sql_data.num);


    // 判断用户信息是否已存在
    if(0 < sql_data.num) {
        net_data->status = ENTRY_EXIST;
        strcpy(net_data->msg, "用户信息已存在，无法重复录入");
        closeDB(&db);
        return ENTRY_EXIST;
    }

    // 插入用户信息
    sprintf(table_sql, "insert into user_info_table values('%s','%s','%s');", user_input->id_info, user_input->user_name, user_input->dept);
    if(-1 == insertData(&db, table_sql)) {
        closeDB(&db);
        return ERROR;
    }
    net_data->status = ENTRY_SUCCESS;
    strcpy(net_data->msg, "用户信息录入成功");

    closeDB(&db);
    return 0;
}




















