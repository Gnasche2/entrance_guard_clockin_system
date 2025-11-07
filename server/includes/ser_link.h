/*===============================================
*   文件名称：ser_link.h
*   创 建 者：     
*   创建日期：2025年10月28日
*   描    述：
================================================*/
#ifndef _SER_LINK_H_
#define _SER_LINK_H_

#include <stdio.h>
#include <sys/types.h>          /* See NOTES */
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h> /* superset of previous */
#include <arpa/inet.h>
#include <unistd.h>
#include <arpa/inet.h>

#define SERVERPORT      8080
#define MAXCONNECTIONS  128

int server_init(const char *ip, unsigned short port, int backlog);

int server_wait(int listenfd);

#endif
