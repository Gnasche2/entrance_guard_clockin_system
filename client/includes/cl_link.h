/*===============================================
 *   文件名称：cl_link.h
 *   创 建 者：     
 *   创建日期：2025年10月28日
 *   描    述：
 ================================================*/
#ifndef _CL_LINK_H_
#define _CL_LINK_H_

#include <stdio.h>
#include <sys/types.h>          /* See NOTES */
#include <sys/socket.h>
#include <netinet/in.h>
#include <netinet/ip.h> /* superset of previous */
#include <arpa/inet.h>

#define SERVERIP    "192.168.2.197"
#define SERVERPORT  8080

int client_connect();

#endif
