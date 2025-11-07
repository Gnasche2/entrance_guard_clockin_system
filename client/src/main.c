/*===============================================
 *   文件名称：main.c
 *   创 建 者：     
 *   创建日期：2025年10月28日
 *   描    述：
 ================================================*/
#include <unistd.h>
#include <string.h>

#include "cl_link.h"
#include "execute_mode.h"
#include "modes.h"

int main(int argc, char *argv[])
{ 
    int cfd = client_connect();
    if(-1 == cfd) {
        perror("client_connect");
        return -1;
    }

    char buf[128];
    MODEINFO mode;
    NETCOMMDATA net_data;
    while(1) {
        logMsg();
        scanf("%s", buf);
        // 确认执行模式
        if(-1 == confirmMode(buf, &mode)){
            continue;
        }
        if(CONFIRM == mode.execute_mode) {
            int res = identifyClockIn(cfd, &mode, &net_data);
            if(-1 == res) {
                perror("identifyClockIn");
                close(cfd);
                return -1;
            }
        } else if(REGISTER == mode.execute_mode) {
            int res = identifyRegister(cfd, &mode, &net_data);
            if(-1 == res) {
                perror("identifyRegister");
                close(cfd);
                return -1;
            } else if(-2 == res) {
                continue;
            }
        }
    }
    close(cfd);
    return 0;
} 
