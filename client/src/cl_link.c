/*===============================================
*   文件名称：cl_link.c
*   创 建 者：     
*   创建日期：2025年10月28日
*   描    述：
================================================*/
#include "cl_link.h"

int client_connect() {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if(-1 == sockfd) {
        perror("socket");
        return -1;
    }

    struct sockaddr_in saddr;
    saddr.sin_family = AF_INET;
    saddr.sin_port = htons(SERVERPORT);
    saddr.sin_addr.s_addr = inet_addr(SERVERIP);
    if(-1 == connect(sockfd, (struct sockaddr *)&saddr, sizeof saddr)) {
        perror("connect");
        return -1;
    }
    return sockfd;
}





