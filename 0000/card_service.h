#ifndef CARD_SERVICE_H
#define CARD_SERVICE_H
int addCard(Card card);
Card* queryCard(const char* pName);
void releaseCardList();
#endif