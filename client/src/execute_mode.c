/*===============================================
 *   文件名称：execute_mode.c
 *   创 建 者：     
 *   创建日期：2025年10月29日
 *   描    述：
 ================================================*/
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/socket.h>

#include "execute_mode.h"
#include "modes.h"
#include "utils.h"

void logMsg() {
    printf("/*************************************/\n");
    printf("/************input   mode*************/\n");
    printf("/***** 1.CONF ************* 2.REG *****/\n");
    printf("/*************************************/\n");
    printf("/*************************************/\n");
}

void confModeMsg() {
    printf("/*************************************/\n");
    printf("/*********** 请输入用户id ************/\n");
    printf("/** id卡:idcard ***** 人脸识别:face **/\n");
    printf("/*************************************/\n");
    printf("/*************************************/\n");
}

void userIdMsg() {
    printf("/*************************************/\n");
    printf("/*********** 请输入用户id ************/\n");
    printf("/*************************************/\n");
    printf("/************ 18位用户id *************/\n");
    printf("/*************************************/\n");
}

void logAccountMsg() {
    printf("/*************************************/\n");
    printf("/********* 请登录管理员账号 ************/\n");
    printf("/************ 用户account *************/\n");
    printf("/************** 用户密码 **************/\n");
    printf("/*************************************/\n");
}



int confirmMode(char *buf, MODEINFO *mode) {
    if(0 == strncasecmp(buf, "conf", 4)) {
        // 确认身份信息打卡
        mode->execute_mode = CONFIRM;
    } else if(0 == strncasecmp(buf, "reg", 3)) {
        // 注册身份信息
        mode->execute_mode = REGISTER;
    } else if(0 == strncasecmp(buf, "idcard", 6)) {
        // id卡确认身份
        mode->execute_mode = IDCARD; 
    } else if(0 == strncasecmp(buf, "face", 4)) {
        // 人脸识别确认身份
        mode->execute_mode = FACE;
    }
    return 0;
}

int identifyClockIn(int cfd, MODEINFO *mode, NETCOMMDATA *net_data) {
    char status;
    char buf[32];
    if(-1 == send(cfd, mode, LEN, MSG_NOSIGNAL)) {
        // 网络断开，重新建立网络连接
        return -1;
    }
    if(-1 == recv(cfd, &status, sizeof status, 0)) {
        return -1;
    }

    if('Y' != status) {
        return -1;
    }

    // 确认打卡模式 ID卡/人脸识别
    confModeMsg();
    scanf("%s", buf);
    confirmMode(buf, mode);

    // 获取用户身份信息/打卡时间/门禁终端号
    userIdMsg();
    scanf("%s", mode->id_info);
    if(-1 == getCurTime(mode->cur_time, sizeof(mode->cur_time))) {
        return -1;
    }
    strcpy(mode->terminal_num, TERMINAL_NUM);

    // 发送身份信息
    if(-1 == send(cfd, mode, LEN, MSG_NOSIGNAL)) {
        return -1;
    }

    // 接收反馈消息
    if(-1 == recv(cfd, net_data, sizeof(*net_data), 0)) {
        return -1;
    }

    if(RULE_PASS == net_data->status) {
        printf("msg:%s\n", net_data->msg);
    } else {
        printf("msg:%s\n", net_data->msg);
    }

    return 0;
}


int identifyRegister(int cfd, MODEINFO *mode, NETCOMMDATA *net_data) {
    char status;
    if(-1 == send(cfd, mode, LEN, MSG_NOSIGNAL)) {
        // 网络断开，重新建立网络连接
        return -1;
    }
    if(-1 == recv(cfd, &status, sizeof status, 0)) {
        return -1;
    }
    printf("status:%c\n", status);

    if('Y' != status) {
        return -1;
    }

    // 获取管理员账号密码
    logAccountMsg();

    ACCOUNTINFO admin_account;
    // 输入管理员账号密码
    scanf("%s", admin_account.admin_id);
    scanf("%s", admin_account.admin_pwd);

    // 发送管理员账号密码
    if(-1 == send(cfd, &admin_account, sizeof admin_account, MSG_NOSIGNAL)) {
        return -1;
    }

    // 接收反馈消息
    if(-1 == recv(cfd, net_data, sizeof(*net_data), 0)) {
        return -1;
    }
    
    if(ADMIN_PASS == net_data->status) {
        printf("msg:%s\n", net_data->msg);
    } else {
        printf("msg:%s\n", net_data->msg);
        return -2;
    }

    // 录入用户身份信息
    confModeMsg();
    char buf[32];
    scanf("%s", buf);
    confirmMode(buf, mode);

    // 获取用户录入身份信息 身份id 用户姓名 部门
    USERINPUT user_input;
    userIdMsg();
    scanf("%s", user_input.id_info);
    printf("/*************************************/\n");
    printf("/*********** 请输入用户姓名 ************/\n");
    printf("/*************************************/\n");
    scanf("%s", user_input.user_name);
    printf("/*************************************/\n");
    printf("/*********** 请输入用户部门 ************/\n");
    printf("/*************************************/\n");
    scanf("%s", user_input.dept);

    // 发送身份信息
    if(-1 == send(cfd, &user_input, sizeof(user_input) , MSG_NOSIGNAL)) {
        return -1;
    }

    // 接收录入结果
    if(-1 == recv(cfd, net_data, sizeof(*net_data), 0)) {
        return -1;
    }
    if(ENTRY_SUCCESS == net_data->status) {
        printf("msg:%s\n", net_data->msg);
    } else {
        printf("msg:%s\n", net_data->msg);
    }
    return 0;
}






