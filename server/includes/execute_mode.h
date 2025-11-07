/*===============================================
*   文件名称：execute_mode.h
*   创 建 者：     
*   创建日期：2025年10月29日
*   描    述：
================================================*/
#ifndef _EXECUTE_MODE_H_
#define _EXECUTE_MODE_H

#define LEN sizeof(MODEINFO)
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

// 模式确认
int confirm_mode(MODEINFO *, NETCOMMDATA *);

// 用户模式 id卡/人脸识别
int idRecognition(MODEINFO *);
int faceRecognition(MODEINFO *);

// 管理员身份确认
int adminConfirm(ACCOUNTINFO *account, NETCOMMDATA *net_data);

// 录入用户身份信息
int entryUserInfo(MODEINFO *mode, USERINPUT *user_input, NETCOMMDATA *net_data);

// 规则校验
char ruleCheck(MODEINFO *mode);
#endif
