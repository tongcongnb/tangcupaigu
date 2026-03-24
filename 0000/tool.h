#ifndef TOOL_H
#define TOOL_H
#include <time.h>  // 必须加，否则 time_t 不认识

// 函数声明统一为 void 类型
void timeToString(time_t t, char* pBuf);
void copy(const char aInput[], char aOutput[], int nSize);

#endif