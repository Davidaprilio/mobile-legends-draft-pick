#ifndef DRAFT_H
#define DRAFT_H

#include "hero.h"
#include "giliran.h"
#include "tim.h"

struct Draft {
    QueueGiliran urutan;
    Tim timA;
    Tim timB;
    bool started;
    int totalGiliran;
};

void initDraft(Draft &draft);
void buildUrutanDraft(QueueGiliran &queueGiliran, int &totalGiliran);
Tim* timFromCode(Draft &draft, char code);

bool banHero(Draft &draft, adrHero h, char codeTime, string &msg);
bool pickHero(Draft &draft, adrHero h, char codeTime, string &msg);
bool prosesGiliran(Draft &draft, ListRole &listRole, int idHero, string &msg);
void timeoutGiliran(Draft &draft, ListRole &listRole, string &msg);
adrHero selectRandomHero(ListRole listHore);
void checkComposisiTim(Tim T, ListRole listHore, bool giveRecommendation);
void showStatusDraft(Draft draft);
void showFinalResult(Draft draft, ListRole listHore);
void resetDraft(Draft &draft, ListRole &listRole);
bool draftEnded(Draft draft);

#endif
