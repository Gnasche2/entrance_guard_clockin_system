/*===============================================
*   文件名称：MODES.h
*   创 建 者：     
*   创建日期：2025年10月28日
*   描    述：
================================================*/
#ifndef _MODES_H_
#define _MODES_H_

#define UNREGISTER      -2
#define CONFIRM         1
#define REGISTER        2
#define LOGIN           3
#define IDCARD          4
#define FACE            5

#define TERMINAL_NUM   "1122334455667788"

// 规则通过
#define RULE_PASS       13
// 规则校验不通过
#define RULE_FAIL       -13
// 重复打卡
#define REPEAT          -3
// 用户未录入
#define ENTRY_NONE        -11

// 管理员身份确认失败
#define ADMIN_FAIL      -4
// 管理员身份确认成功
#define ADMIN_PASS      4

// 录入用户成功
#define ENTRY_SUCCESS    12
// 录入用户已存在
#define ENTRY_EXIST     -14
// 录入用户失败
#define ENTRY_FAIL      -12


#define ERROR            -1

#endif
