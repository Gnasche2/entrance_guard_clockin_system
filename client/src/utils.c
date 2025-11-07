/*===============================================
 *   文件名称：utils.c
 *   创 建 者：     
 *   创建日期：2025年10月30日
 *   描    述：
 ================================================*/

#include "utils.h"

int getCurTime(char *tm, int len) {
    time_t now;
    struct tm *local_time;

    time(&now);
    local_time = localtime(&now);
    if(NULL == local_time) {
        perror("localtime");
        return -1;
    }

    if(0 == strftime(tm, len, "%Y-%m-%d %H:%M:%S", local_time)) {
        fprintf(stderr, "the result string exceed max bytes!\n");
        return -1;
    }
    return 0;
}
