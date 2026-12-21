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
