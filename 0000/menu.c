#include<stdio.h>
#include"model.h"
#include<time.h>
#include<string.h>
#include<stdlib.h>//_countof可以在这里定义//
#include"card_service.h"
#include"tool.h"
int getSize(const char* pInfo);
void outputMenu() {
    printf("-------------------\n");
    printf("  欢迎进入计费管理系统\n");
    printf("1. 添加卡\n");
    printf("2. 查询卡\n");
    printf("3. 上机\n");
    printf("4. 下机\n");
    printf("5. 充值\n");
    printf("6. 退费\n");
    printf("7. 查询统计\n");
    printf("8. 注销卡\n");
    printf("-------------------\n");
    printf("请选择菜单项编号(0~8)：");
}
void add() {
    struct Card card;
    char aName[32] = { '\0' };
    char aPwd[20] = { '\0' };
    int nNameSize = 0;
    int nPwdSize = 0;
    printf("------添加卡------\n");
    printf("请添加卡号:");
    scanf_s("%s", card.aName, (unsigned)_countof(card.aName));//后面那一坨是为了解决缓冲区大小参数缺失的问题//
    printf("请输入密码:");
    scanf_s("%s", card.aPwd, (unsigned)_countof(card.aPwd));///同上//
    //判断卡号或密码长度// 
    nNameSize = getSize(card.aName);
    nPwdSize = getSize(card.aPwd);
    if (nNameSize > 18 || nPwdSize>8) {
        printf("卡号或密码太长");
        return;
    }
   
    printf("请输入开卡金额:");
    scanf_s("%f", &card.fBalance);
    card.fTotalUse = card.fBalance;
    card.nUseCount = 0;
    card.nStatus = 0;
    card.nDel = 0;
    card.tStart = card.tEnd = card.tLastUse = time(NULL);
    addCard(card);
    printf("\n");
    printf("-----添加的卡信息如下----\n");
    printf("卡号\t密码\t卡状态\t余额\n");
    printf("%s\t%s\t%d\t%.0f\n",  card.aName, card.aPwd, card.nStatus, card.fBalance);
    
}
int getSize(const char* pInfo)
{
    int nSize = 0;
    while (*(pInfo + nSize) != '\0')
    {
        nSize++;
    }
    return nSize;
}

void copy(const char aInput[], char aOutput[], int nSize) {
    int i;
    for (i = 0; i < nSize; i++) {
        aOutput[i] = aInput[i];
        if (aOutput[i] == '\0') {
            break;
        }
    }
    
}
void query() {
    char aName[18] = { 0 };
    char aTime[20] = { 0 };
    Card* pCard = NULL;
    printf("请输入查询的卡号:");
    scanf_s("%s", aName, (unsigned)_countof(aName));
    pCard = queryCard(aName);

    if (pCard != NULL) {
        timeToString(pCard->tLastUse, aTime);
        printf("查询到的信息如下\n");
        printf("卡号\t状态\t余额\t累计使用\t使用次数\t上次使用时间\n");
        printf("%s\t%d\t%0.1f\t%0.1f\t\t%d\t\t%s\n",
            pCard->aName,
            pCard->nStatus,
            pCard->fBalance,
            pCard->fTotalUse,
            pCard->nUseCount,
            aTime);
    }
    else {
        printf("未找到该卡号信息\n");
    }
}
   
void exitApp() {
    releaseCardList();
}