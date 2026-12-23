#include "draft.h"
#include <cstdlib>

const int MAKS_PICK = 5;

// buat satu fase di queue
void addFase(QueueGiliran &queue, int &number, string polaTim, string action, string fase) {
    for (int i = 0; i < (int)polaTim.length(); i++) {
        enqueue(queue, allocateGiliran(number, polaTim[i], action, fase));
        number++;
    }
}

/*
    Urutan draft:
      Ban Fase 1  : A B A B A B
      Pick Fase 1 : A B B A A B
      Ban Fase 2  : B A B A
      Pick Fase 2 : B A A B
    20 giliran, setiap tim 5 ban dan 5 pick.
*/
void buildUrutanDraft(QueueGiliran &queue, int &totalGiliran) {
    int number = 1;
    addFase(queue, number, "ABABAB", "BAN",  "Ban Fase 1");
    addFase(queue, number, "ABBAAB", "PICK", "Pick Fase 1");
    addFase(queue, number, "BABA",   "BAN",  "Ban Fase 2");
    addFase(queue, number, "BAAB",   "PICK", "Pick Fase 2");
    totalGiliran = number - 1;
}

void initDraft(Draft &draft) {
    createQueue(draft.urutan);
    createTim(draft.timA, 'A', "Blue Side");
    createTim(draft.timB, 'B', "Red Side");
    buildUrutanDraft(draft.urutan, draft.totalGiliran);
    draft.started = false;
}

Tim* timFromCode(Draft &draft, char code) {
    if (code == 'A') return &draft.timA;
    return &draft.timB;
}

bool draftEnded(Draft draft) {
    return isEmptyQueue(draft.urutan);
}

bool banHero(Draft &draft, adrHero hero, char kodeTim, string &msg) {
    if (hero->info.status != STATUS_AVAILABLE) {
        msg = hero->info.name + " tidak bisa di-ban karena sudah " + statusToString(hero->info) + ".";
        return false;
    }
    Tim *tim = timFromCode(draft, kodeTim);
    hero->info.status = STATUS_BAN;
    hero->info.tim = kodeTim;
    insertLastChoice(tim->ban, allocateChoice(hero));
    msg = string("Tim ") + kodeTim + " mem-BAN " + hero->info.name + " (" + hero->info.role + ").";
    return true;
}

bool pickHero(Draft &draft, adrHero hero, char kodeTim, string &msg) {
    Tim *tim = timFromCode(draft, kodeTim);
    if (hero->info.status != STATUS_AVAILABLE) {
        msg = hero->info.name + " tidak bisa dipick karena sudah " + statusToString(hero->info) + ".";
        return false;
    }
    if (countChoice(tim->pick) >= MAKS_PICK) {
        msg = string("Tim ") + kodeTim + " sudah memiliki 5 hero.";
        return false;
    }
    hero->info.status = STATUS_PICK;
    hero->info.tim = kodeTim;
    insertLastChoice(tim->pick, allocateChoice(hero));
    msg = string("Tim ") + kodeTim + " mem-PICK " + hero->info.name + " (" + hero->info.role + ").";
    return true;
}

bool prosesGiliran(Draft &draft, ListRole &listRole, int idHero, string &msg) {
    if (draftEnded(draft)) {
        msg = "Draft sudah selesai.";
        return false;
    }
    adrHero h = findHeroById(listRole, idHero);
    if (h == nullptr) {
        msg = "Hero dengan ID tersebut tidak ditemukan.";
        return false;
    }

    adrGiliran g = front(draft.urutan);
    bool berhasil;
    if (g->info.aksi == "BAN") {
        berhasil = banHero(draft, h, g->info.tim, msg);
    } else {
        berhasil = pickHero(draft, h, g->info.tim, msg);
    }

    if (berhasil) {
        adrGiliran selesai;
        dequeue(draft.urutan, selesai);
        delete selesai;
        draft.started = true;
    }
    return berhasil;
}

// memilih hero tersedia secara acak dengan traversal MLL
adrHero selectRandomHero(ListRole LR) {
    int n = countHeroStatus(LR, STATUS_AVAILABLE);
    if (n == 0) return nullptr;
    int target = rand() % n;
    int i = 0;
    adrRole R = LR.first;
    while (R != nullptr) {
        adrHero p = R->child.first;
        while (p != nullptr) {
            if (p->info.status == STATUS_AVAILABLE) {
                if (i == target) return p;
                i++;
            }
            p = p->next;
        }
        R = R->next;
    }
    return nullptr;
}

/*
    mensimulasikan kehabisan waktu saat giliran draft pick. Jika waktu habis:
    - BAN  : dilewati (tidak ada hero yang di-ban)
    - PICK : random pick hero yang masih tersedia
*/
void timeoutGiliran(Draft &draft, ListRole &listRole, string &msg) {
    if (draftEnded(draft)) {
        msg = "Draft sudah selesai.";
        return;
    }
    adrGiliran g = front(draft.urutan);
    if (g->info.aksi == "BAN") {
        msg = string("Waktu habis! Tim ") + g->info.tim + " tidak melakukan ban.";
    } else {
        msg = string("Waktu habis! Tim ") + g->info.tim + " tidak melakukan pick.";
        adrHero h = selectRandomHero(listRole);
        if (h == nullptr) {
            msg = "Tidak ada hero tersedia untuk dipilih otomatis.";
            return;
        }
        string info;
        pickHero(draft, h, g->info.tim, info);
        msg = "Waktu habis! Sistem memilih otomatis. " + info;
    }
    adrGiliran selesai;
    dequeue(draft.urutan, selesai);
    delete selesai;
    draft.started = true;
}

int countPickRole(Tim tim, string role) {
    int n = 0;
    adrChoice p = tim.pick.first;
    while (p != nullptr) {
        if (p->hero->info.role == role) n++;
        p = p->next;
    }
    return n;
}

// apakah lane sudah terisi, minimal satu hero dari role mana pun
bool laneFilled(Tim tim, ListRole listRole, string lane) {
    adrRole pRole = listRole.first;
    while (pRole != nullptr) {
        if (pRole->info.lane == lane && countPickRole(tim, pRole->info.name) > 0) {
            return true;
        }
        pRole = pRole->next;
    }
    return false;
}


// agar lane tidak dicek dua kali
bool laneAlreadyCheck(ListRole listRole, adrRole role) {
    adrRole pRole = listRole.first;
    while (pRole != role) {
        if (pRole->info.lane == role->info.lane) return true;
        pRole = pRole->next;
    }
    return false;
}

void showLaneRecomendation(ListRole LR, string lane) {
    int jumlah = 0;
    adrRole R = LR.first;
    cout << "      Rekomendasi: ";
    while (R != nullptr && jumlah < 3) {
        if (R->info.lane == lane) {
            adrHero h = R->child.first;
            while (h != nullptr && jumlah < 3) {
                if (h->info.status == STATUS_AVAILABLE) {
                    if (jumlah > 0) cout << ", ";
                    cout << h->info.id << "-" << h->info.name;
                    jumlah++;
                }
                h = h->next;
            }
        }
        R = R->next;
    }
    if (jumlah == 0) cout << "(tidak ada hero tersedia)";
    cout << endl;
}

void checkComposisiTim(Tim tim, ListRole listRole, bool giveRecommendation) {
    cout << "\n--- Komposisi Tim " << tim.code << " (" << tim.name << ") ---" << endl;
    cout << "  Hero dipick: " << countChoice(tim.pick) << "/" << MAKS_PICK << endl;

    adrRole R = listRole.first;
    while (R != nullptr) {
        cout << "  " << R->info.name << " : " << countPickRole(tim, R->info.name) << endl;
        R = R->next;
    }

    int laneKosong = 0;
    R = listRole.first;
    while (R != nullptr) {
        if (!laneAlreadyCheck(listRole, R) && !laneFilled(tim, listRole, R->info.lane)) {
            if (laneKosong == 0) cout << "  Lane yang belum terisi:" << endl;
            cout << "    - " << R->info.lane << endl;
            if (giveRecommendation && countChoice(tim.pick) < MAKS_PICK) {
                showLaneRecomendation(listRole, R->info.lane);
            }
            laneKosong++;
        }
        R = R->next;
    }

    if (laneKosong == 0) {
        cout << "  Semua lane (EXP, Jungle, Mid, Gold, Roam) sudah terisi. Komposisi seimbang!" << endl;
    }
}

void showStatusDraft(Draft draft) {
    cout << "\n========== STATUS DRAFT ==========" << endl;
    if (draftEnded(draft)) {
        cout << "Draft: SELESAI" << endl;
    } else {
        adrGiliran g = front(draft.urutan);
        cout << "Giliran sekarang : " << g->info.nomor << "/" << draft.totalGiliran
             << " [" << g->info.fase << "] Tim " << g->info.tim << " - " << g->info.aksi << endl;
    }
    cout << "\nTim A (" << draft.timA.name << ")" << endl;
    cout << "  Ban  : "; showChoice(draft.timA.ban);  cout << endl;
    cout << "  Pick : "; showChoice(draft.timA.pick); cout << endl;
    cout << "\nTim B (" << draft.timB.name << ")" << endl;
    cout << "  Ban  : "; showChoice(draft.timB.ban);  cout << endl;
    cout << "  Pick : "; showChoice(draft.timB.pick); cout << endl;
    cout << "==================================" << endl;
}

void showFinalResult(Draft draft, ListRole listRole) {
    cout << "\n##################################" << endl;
    cout << "#        DRAFT PICK SELESAI      #" << endl;
    cout << "##################################" << endl;
    showStatusDraft(draft);
    checkComposisiTim(draft.timA, listRole, false);
    checkComposisiTim(draft.timB, listRole, false);
}

void resetDraft(Draft &draft, ListRole &listRole) {
    adrRole pRole = listRole.first;
    while (pRole != nullptr) {
        adrHero h = pRole->child.first;
        while (h != nullptr) {
            h->info.status = STATUS_AVAILABLE;
            h->info.tim = '-';
            h = h->next;
        }
        pRole = pRole->next;
    }
    clearChoice(draft.timA.ban);
    clearChoice(draft.timA.pick);
    clearChoice(draft.timB.ban);
    clearChoice(draft.timB.pick);
    clearQueue(draft.urutan);
    buildUrutanDraft(draft.urutan, draft.totalGiliran);
    draft.started = false;
}
