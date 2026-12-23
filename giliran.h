#ifndef GILIRAN_H
#define GILIRAN_H

#include <iostream>
#include <string>
using namespace std;


// ADT Queue Giliran Draft

struct Giliran {
    int nomor;      // nomor urut giliran (1..20)
    char tim;       // 'A' atau 'B'
    string aksi;    // "BAN" atau "PICK"
    string fase;    // contoh: "Ban Fase 1", "Pick Fase 1"
};


typedef struct elmGiliran *adrGiliran;

struct elmGiliran {
    Giliran info;
    adrGiliran next;
};

struct QueueGiliran {
    adrGiliran head;
    adrGiliran tail;
};

void createQueue(QueueGiliran &queue);
bool isEmptyQueue(QueueGiliran queue);
adrGiliran allocateGiliran(int number, char tim, string action, string fase);
void enqueue(QueueGiliran &queue, adrGiliran p);
void dequeue(QueueGiliran &queue, adrGiliran &p);
adrGiliran front(QueueGiliran queue);
int sizeQueue(QueueGiliran queue);
void clearQueue(QueueGiliran &queue);
void printQueue(QueueGiliran queue);

#endif
