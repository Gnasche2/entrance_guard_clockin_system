/*===============================================
 *   文件名称：main.c
 *   创 建 者：     
 *   创建日期：2025年10月28日
 *   描    述：
 ================================================*/
#include <pthread.h>
#include <sys/epoll.h>
#include <sqlite3.h>

#include "ser_link.h"
#include "execute_mode.h"
#include "modes.h"
#include "global.h"

pthread_mutex_t db_mutex;  // 定义数据库访问互斥锁

struct node {
    int fd;
    int epfd;
};

void errFunc(int fd, int epfd) {
    perror("threadpool_add_task");
    epoll_ctl(epfd, EPOLL_CTL_DEL, fd, NULL);
    close(fd);
};

void *pthread_handler(void *arg) {
    struct node *pnode = (struct node *)arg;
    int fd = pnode->fd;
    int epfd = pnode->epfd;

    MODEINFO mode;
    NETCOMMDATA net_data;
    ACCOUNTINFO admin_account;
    USERINPUT user_input;
    int executemode;
    char resMsg[256];
    while(1) {
        // puts("while start");
        // 接收执行模式，默认确认身份
        if(0 >= recv(fd, &mode, LEN, 0)){
            errFunc(fd, epfd);
            break;
        }
        
        // 根据传输内容确认执行模式
        confirm_mode(&mode, &net_data);
        if(CONFIRM == net_data.status) {
            if(-1 == send(fd, &mode.status, 1, MSG_NOSIGNAL)) {
                errFunc(fd, epfd);
                break;
            }

            if(-1 == recv(fd, &mode, LEN, 0)) {
                errFunc(fd, epfd);
                break;
            }
        
            // 判断识别身份模式
            confirm_mode(&mode, &net_data);

            printf("net_data.status=%d\n", net_data.status);
            printf("net_data.msg=%s\n", net_data.msg);

            // 校验打卡用户信息
            if(-1 == send(fd, &net_data, sizeof(net_data), MSG_NOSIGNAL)) {
                errFunc(fd, epfd);
                break;
            }

        }

        if(REGISTER == net_data.status) {
            if(-1 == send(fd, &mode.status, 1, MSG_NOSIGNAL)) {
                errFunc(fd, epfd);
                break;
            }

            // 接收管理员账户信息
            if(-1 == recv(fd, &admin_account, sizeof(admin_account), 0)) {
                errFunc(fd, epfd);
                break;
            }
            printf("admin_id=%s\n", admin_account.admin_id);
            printf("admin_pwd=%s\n", admin_account.admin_pwd);

            // 管理员身份确认
            if(ERROR ==adminConfirm(&admin_account, &net_data)) {
                errFunc(fd, epfd);
                break;
            }
            if(-1 == send(fd, &net_data, sizeof(net_data), MSG_NOSIGNAL)) {
                errFunc(fd, epfd);
                break;
            }

            // 管理员身份确认成功，录入用户身份
            if(ADMIN_PASS == net_data.status) {
                // 接收用户身份信息
                if(-1 == recv(fd, &user_input, sizeof(user_input), 0)) {
                    errFunc(fd, epfd);
                    break;
                }
                // 执行身份录入
                if(ERROR == entryUserInfo(&mode, &user_input, &net_data)) {
                    errFunc(fd, epfd);
                    break;
                }
                // 发送录入结果
                if(-1 == send(fd, &net_data, sizeof(net_data), MSG_NOSIGNAL)) {
                    errFunc(fd, epfd);
                    break;
                }
            } else {
                continue;
            }

        }

        if(ENTRY_NONE == net_data.status) {
            continue;
        }

        puts("end");

    }
    epoll_ctl(epfd, EPOLL_CTL_DEL, fd, NULL);
    close(fd);
}

int threadpool_add_task(struct node *arg) {
    pthread_t pid;

    if(0 != pthread_create(&pid, NULL, pthread_handler, arg)) {
        fprintf(stderr, "pthread_create err!\n");
        return -1;
    }
    if(0 != pthread_detach(pid)){
        fprintf(stderr, "pthread_detach err\n");
        return -1;
    }

    return 0;
}

int main(int argc, char *argv[])
{ 
    struct node arg;
    // 初始化监听套接字
    int listenfd = server_init("0", SERVERPORT, MAXCONNECTIONS);
    if(-1 == listenfd) {
        perror("server_init");
        return -1;
    }
    // 创建epoll实例
    int epfd = epoll_create(1);
    if(-1 == epfd) {
        perror("epoll");
        close(listenfd);
        return -1;
    }

    // 添加监听套接字到关心文件描述符结构体数组
    struct epoll_event event, events[MAXCONNECTIONS];
    event.events = EPOLLIN;
    event.data.fd = listenfd;
    if(-1 == epoll_ctl(epfd, EPOLL_CTL_ADD, listenfd, &event)) {
        perror("epoll_ctl_add");
        close(listenfd);
        return -1;
    } 

    // 初始化互斥锁
    pthread_mutex_init(&db_mutex, NULL);

    while(1) {
        // 阻塞等待关心描述符及事件就绪
        int nfds = epoll_wait(epfd, events, MAXCONNECTIONS, -1);
        if(-1 == nfds) {
            perror("epoll_wait");
            close(listenfd);
            return -1;
        }
        // 遍历已就绪文件描述符
        for(int i = 0; i < nfds; i++) {
            // 判断就绪事件是否读事件
            if(events[i].events == EPOLLIN) {
                int fd = events[i].data.fd;
                // 判断是否监听套接字
                if(fd == listenfd) {
                    // 创建通信套接字，并加入关心套接字事件结构体数组
                    int confd = server_wait(listenfd);
                    if(-1 == confd) {
                        perror("server_wait");
                        continue;
                    }
                    event.events = EPOLLIN;
                    event.data.fd = confd;
                    if(-1 == epoll_ctl(epfd, EPOLL_CTL_ADD, confd, &event)) {
                        perror("epoll_ctl_add");
                        close(confd);
                        continue;
                    }
                } else {
                    // puts("tong xin");
                        arg.fd = fd;
                        arg.epfd = epfd;
                    // 判断是通信套接字，线程池执行多任务
                    int res = threadpool_add_task(&arg);
                    if(-1 == res) {
                        perror("threadpool_add_task");
                        epoll_ctl(epfd, EPOLL_CTL_DEL, fd, NULL);
                        close(fd);
                        continue;
                    }
                    // 在成功添加任务后立即移除文件描述符
                    epoll_ctl(epfd, EPOLL_CTL_DEL, fd, NULL);
                    // close(fd);
                }
            }
        }
    }
    // 销毁锁和数据库连接
    pthread_mutex_destroy(&db_mutex);
    close(listenfd);
    return 0;
} 












