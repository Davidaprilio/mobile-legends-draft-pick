#ifndef TIM_H
#define TIM_H

#include "hero.h"

/*
    ADT Singly Linked List hasil draft per tim.
    Elemen list hanya menyimpan pointer ke node hero di MLL,
    sehingga data hero tidak diduplikasi dan status hero tetap satu sumber.
*/

typedef struct elmChoice *adrChoice;

struct elmChoice {
    adrHero hero;
    adrChoice next;
};

struct ListChoice {
    adrChoice first;
};

struct Tim {
    char code; // 'A' atau 'B'
    string name; // eg: "Blue Side"
    ListChoice ban; // hero yang di-ban tim ini
    ListChoice pick; // hero yang dipick tim ini
};

void createListChoice(ListChoice &listChoice);
bool isEmptyChoice(ListChoice listChoice);
adrChoice allocateChoice(adrHero hero);
void insertLastChoice(ListChoice &listChoice, adrChoice pChoice);
int countChoice(ListChoice listChoice);
void clearChoice(ListChoice &listChoice);
void showChoice(ListChoice listChoice);

void createTim(Tim &tim, char code, string name);

#endif
