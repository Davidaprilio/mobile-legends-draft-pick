#ifndef HERO_H
#define HERO_H

#include <iostream>
#include <string>
using namespace std;

const int STATUS_AVAILABLE = 0;
const int STATUS_BAN       = 1;
const int STATUS_PICK      = 2;

struct Hero {
    int id;
    string name;
    string role;
    int status; // STATUS_AVAILABLE / STATUS_BAN / STATUS_PICK
    char tim; // '-' jika belum dipakai, 'A' / 'B' jika sudah di-ban/pick
};

typedef struct elmHero *adrHero;

struct elmHero {
    Hero info;
    adrHero next;
};

struct ListHero {
    adrHero first;
};

struct Role {
    string name;
    string lane; // lane utama role di MLBB (EXP, Jungle, Mid, Gold, Roam)
};

typedef struct elmRole *adrRole;

struct elmRole {
    Role info;
    ListHero child;
    adrRole next;
};

struct ListRole {
    adrRole first;
};

void createListRole(ListRole &listRoleistRole);
void insertLastRole(ListRole &listRole, adrRole pRole);
bool isEmptyRole(ListRole listRole);
adrRole allocateRole(string roleName, string lane);

void createListHero(ListHero &listRole);
bool isEmptyHero(ListHero listRole);
void insertLastHero(ListHero &listRole, adrHero pHero);
void deleteFirstHero(ListHero &listRole, adrHero &pHero);
void deleteAfterHero(ListHero &listRole, adrHero prec, adrHero &pHero);
adrHero allocateHero(int heroId, string heroName, string role);

void addHero(ListRole &listRole, string roleName, int heroId, string heroName, bool &success, string &msg);
bool removeHero(ListRole &listRole, int heroId, string &msg);
int countHeroStatus(ListRole listRole, int status);
int countHeroRoleStatus(adrRole pRole, int status);
adrHero findHeroById(ListRole listRole, int heroId);
adrHero findHeroByName(ListRole listRole, string heroName);

void showAllHero(ListRole listRole);
void showAvailableHero(ListRole listRole);
void searchHero(ListRole listRole, string keyword);

string statusToString(Hero hero);
string toLowerCase(string s);
bool searchText(string text, string keyword);

#endif
