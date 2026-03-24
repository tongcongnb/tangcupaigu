#ifndef MODEL_H
#define MODEL_H
#include <time.h>
typedef struct Card
{
	char aName[18];//卡号
	char  aPwd[8];//密码

	int nStatus;      // 卡状态
	float fTotalUse;    // 累计使用
	int nUseCount;    // 使用次数
	float fBalance;   // 余额
	int nDel;         // 删除标记

	time_t tStart;    // 开卡时间
	time_t tEnd;      // 截止时间
	time_t tLastUse;  // 最后使用时间
}Card;

typedef struct CardNode {
	Card data;
	struct CardNode* next;
} CardNode, * lpCardNode;

#endif
