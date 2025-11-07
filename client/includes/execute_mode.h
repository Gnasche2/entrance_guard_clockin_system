/*===============================================
*   文件名称：execute_mode.h
*   创 建 者：     
*   创建日期：2025年10月29日
*   描    述：
================================================*/
#ifndef _EXECUTE_MODE_H_
#define _EXECUTE_MODE_H_

#include "modes.h"

#define LEN sizeof(MODEINFO)
// 用户打卡信息
typedef struct mode {
    char status;        // 服务端返回执行状态
    int execute_mode;   // 执行模式 确认身份/注册身份/ID卡/人脸识别
    char id_info[32];      // 用户身份信息
    char cur_time[32];     // 打卡时间
    char terminal_num[32];  // 客户端终端编号
}MODEINFO;

typedef struct data {
    int len;
    int status;
    char msg[256];
}NETCOMMDATA;

// 管理员账户 密码 管理员权限等级
typedef struct account {
    char admin_id[32];
    char admin_pwd[32];
    int admin_level;
}ACCOUNTINFO;

// 用户录入信息 身份id 用户姓名 部门
typedef struct user_input {
    char id_info[32];      // 用户身份信息
    char user_name[32];    // 用户姓名
    char dept[32];         // 用户部门
}USERINPUT;

void logMsg();

void confModeMsg();

void userIdMsg();

void logAccountMsg();

// 模式确认
int confirmMode(char *, MODEINFO *);

// 身份确认打卡
int identifyClockIn(int, MODEINFO *, NETCOMMDATA *);

// 身份注册
int identifyRegister(int, MODEINFO *, NETCOMMDATA *);

#endif
