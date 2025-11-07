/*===============================================
 *   文件名称：ser_link.c
 *   创 建 者：     
 *   创建日期：2025年10月28日
 *   描    述：
 ================================================*/
#include "ser_link.h"

int server_init(const char *ip, unsigned short port, int backlog) {
    int sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if(-1 == sockfd) {
        return -1;
    }

    struct sockaddr_in saddr;
    saddr.sin_family = AF_INET;
    saddr.sin_port = htons(port);
    saddr.sin_addr.s_addr = inet_addr(ip);
    if(-1 == bind(sockfd, (struct sockaddr *)&saddr, sizeof saddr)) {
        close(sockfd);
        return -1;
    }

    int ok = 1;
    if(-1 == setsockopt(sockfd, SOL_SOCKET, SO_REUSEADDR, &ok, 4)) {
        close(sockfd);
        return -1;
    }

    if(-1 == listen(sockfd, backlog)) {
        close(sockfd);
        return -1;
    }

    return sockfd;
}

int server_wait(int listenfd) {
    struct sockaddr_in caddr;
    socklen_t len = sizeof caddr;
    int nfd = accept(listenfd, (struct sockaddr *)&caddr, &len);
    if(-1 == nfd) {
        perror("accept");
        return -1;
    }
    return nfd;
}

















