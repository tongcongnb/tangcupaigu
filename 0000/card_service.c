#include"model.h"
#include<string.h>
#include"globe.h"
#include<stdlib.h>

lpCardNode cardList = NULL;
//初始化链表
int intitCardList() {
	lpCardNode head = NULL;
	head = (lpCardNode)malloc(sizeof(CardNode));
	if (head != NULL) {
		head->next = NULL;
		cardList = head;
		return TRUE;
	}
	return FALSE;
}
int addCard(Card card) {
	lpCardNode cur = NULL;
	if (cardList == NULL) {
		intitCardList();   
	}
	cur = (lpCardNode)malloc(sizeof(CardNode));
	if (cur != NULL) {
		cur->data = card;
		cur->next = NULL;
		// 遍历到链表末尾（头节点不存数据，从 cardList->next 开始）
		lpCardNode p = cardList;
		while (p->next != NULL) {
			p = p->next;
		}
		p->next = cur;
		return TRUE;
	}
	return FALSE;
}
void releaseCardList()
{
	lpCardNode cur;
	if (cardList != NULL)
	{
		while (cardList->next != NULL)
		{
			cur = cardList->next;
			free(cur);
			cur = NULL;
		}
	}
}
Card* queryCard(const char* pName) {
	if (cardList == NULL || cardList->next == NULL) {
		return NULL;  // 链表未初始化或为空
	}
	lpCardNode p = cardList->next;  // 跳过空头节点
	while (p != NULL) {
		if (strcmp(pName, p->data.aName) == 0) {
			return &(p->data);
		}
		p = p->next;
	}
	return NULL;  // 未找到
}
Card* queryCards(const char* pName, int* pIndex)
{
	lpCardNode node = NULL;
	Card* pCard = NULL;    // 保存查询到的符合条件的卡信息
	*pIndex = 0;

	if (cardList != NULL)
	{
		node = cardList->next;
		// 遍历链表
		while (node != NULL)
		{
			// 判断当前结点中的卡号是否包含输入的关键字
			if (strstr(node->data.aName, pName) != NULL)
			{
				// 如果包含，则保存结点中的数据
				if (*pIndex == 0)
				{
					// 第一次匹配：分配内存
					pCard = (Card*)malloc(sizeof(Card));
				}
				else
				{
					// 后续匹配：重新扩容内存
					pCard = (Card*)realloc(pCard, (*pIndex + 1) * sizeof(Card));
				}
				pCard[*pIndex] = node->data;
				(*pIndex)++;
			}
			// 将指针指向下一个结点
			node = node->next;
		}
	}
	return pCard;
}