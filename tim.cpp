#include "tim.h"

void createListChoice(ListChoice &listChoice) {
    listChoice.first = nullptr;
}

bool isEmptyChoice(ListChoice listChoice) {
    return listChoice.first == nullptr;
}

adrChoice allocateChoice(adrHero hero) {
    adrChoice p = new elmChoice;
    p->hero = hero;
    p->next = nullptr;
    return p;
}

void insertLastChoice(ListChoice &listChoice, adrChoice pChoice) {
    if (isEmptyChoice(listChoice)) {
        listChoice.first = pChoice;
    } else {
        adrChoice q = listChoice.first;
        while (q->next != nullptr) {
            q = q->next;
        }
        q->next = pChoice;
    }
}

int countChoice(ListChoice listChoice) {
    int n = 0;
    adrChoice p = listChoice.first;
    while (p != nullptr) {
        n++;
        p = p->next;
    }
    return n;
}

void clearChoice(ListChoice &listChoice) {
    while (listChoice.first != nullptr) {
        adrChoice p = listChoice.first;
        listChoice.first = p->next;
        delete p;
    }
}

void showChoice(ListChoice listChoice) {
    if (isEmptyChoice(listChoice)) {
        cout << "-";
        return;
    }
    adrChoice p = listChoice.first;
    while (p != nullptr) {
        cout << p->hero->info.name << " (" << p->hero->info.role << ")";
        if (p->next != nullptr) cout << ", ";
        p = p->next;
    }
}

void createTim(Tim &tim, char code, string name) {
    tim.code = code;
    tim.name = name;
    createListChoice(tim.ban);
    createListChoice(tim.pick);
}
