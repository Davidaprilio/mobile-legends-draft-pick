#include "hero.h"

void createListRole(ListRole &listRole) {
    listRole.first = nullptr;
}

bool isEmptyRole(ListRole listRole) {
    return listRole.first == nullptr;
}

adrRole allocateRole(string roleName, string lane) {
    adrRole pRole = new elmRole;
    pRole->info.name = roleName;
    pRole->info.lane = lane;
    createListHero(pRole->child);
    pRole->next = nullptr;
    return pRole;
}


void insertLastRole(ListRole &listRole, adrRole p) {
    if (isEmptyRole(listRole)) {
        listRole.first = p;
    } else {
        adrRole q = listRole.first;
        while (q->next != nullptr) {
            q = q->next;
        }
        q->next = p;
    }
}

adrRole findRole(ListRole listRole, string roleName) {
    adrRole firstRole = listRole.first;
    while (firstRole != nullptr) {
        if (toLowerCase(firstRole->info.name) == toLowerCase(roleName)) {
            return firstRole;
        }
        firstRole = firstRole->next;
    }
    return nullptr;
}




void createListHero(ListHero &listHero) {
    listHero.first = nullptr;
}

bool isEmptyHero(ListHero listHero) {
    return listHero.first == nullptr;
}

adrHero allocateHero(int idHero, string heroName, string role) {
    adrHero p = new elmHero;
    p->info.id = idHero;
    p->info.name = heroName;
    p->info.role = role;
    p->info.status = STATUS_AVAILABLE;
    p->info.tim = '-';
    p->next = nullptr;
    return p;
}

void insertLastHero(ListHero &listHero, adrHero pHero) {
    if (isEmptyHero(listHero)) {
        listHero.first = pHero;
    } else {
        adrHero q = listHero.first;
        while (q->next != nullptr) {
            q = q->next;
        }
        q->next = pHero;
    }
}

void deleteFirstHero(ListHero &listHero, adrHero &pHero) {
    pHero = nullptr;
    if (!isEmptyHero(listHero)) {
        pHero = listHero.first;
        listHero.first = pHero->next;
        pHero->next = nullptr;
    }
}

void deleteAfterHero(ListHero &listHero, adrHero prec, adrHero &pHero) {
    pHero = nullptr;
    if (prec != nullptr && prec->next != nullptr) {
        pHero = prec->next;
        prec->next = pHero->next;
        pHero->next = nullptr;
    }
}

void addHero(ListRole &listRole, string roleName, int heroId, string heroName, bool &success, string &msg) {
    success = false;
    adrRole role = findRole(listRole, roleName);
    if (role == nullptr) {
        msg = "Role \"" + roleName + "\" tidak ditemukan.";
    } else if (findHeroById(listRole, heroId) != nullptr) {
        msg = "ID hero sudah dipakai hero lain.";
    } else if (findHeroByName(listRole, heroName) != nullptr) {
        msg = "Hero dengan nama tersebut sudah ada.";
    } else {
        insertLastHero(role->child, allocateHero(heroId, heroName, role->info.name));
        success = true;
        msg = "Hero " + heroName + " berhasil ditambahkan ke role " + role->info.name + ".";
    }
}

bool removeHero(ListRole &listRole, int idHero, string &msg) {
    adrRole firstRole = listRole.first;
    while (firstRole != nullptr) {
        adrHero prec = nullptr;
        adrHero hero = firstRole->child.first;
        while (hero != nullptr && hero->info.id != idHero) {
            prec = hero;
            hero = hero->next;
        }
        if (hero != nullptr) {
            if (hero->info.status != STATUS_AVAILABLE) {
                msg = "Hero " + hero->info.name + " sedang dipakai di draft, tidak bisa dihapus.";
                return false;
            }
            adrHero hapus;
            if (prec == nullptr) {
                deleteFirstHero(firstRole->child, hapus);
            } else {
                deleteAfterHero(firstRole->child, prec, hapus);
            }
            msg = "Hero " + hapus->info.name + " berhasil dihapus dari role " + firstRole->info.name + ".";
            delete hapus;
            return true;
        }
        firstRole = firstRole->next;
    }
    msg = "Hero dengan ID tersebut tidak ditemukan.";
    return false;
}

adrHero findHeroById(ListRole listRole, int idHero) {
    adrRole R = listRole.first;
    while (R != nullptr) {
        adrHero p = R->child.first;
        while (p != nullptr) {
            if (p->info.id == idHero) {
                return p;
            }
            p = p->next;
        }
        R = R->next;
    }
    return nullptr;
}

adrHero findHeroByName(ListRole listRole, string heroName) {
    string target = toLowerCase(heroName);
    adrRole R = listRole.first;
    while (R != nullptr) {
        adrHero p = R->child.first;
        while (p != nullptr) {
            if (toLowerCase(p->info.name) == target) {
                return p;
            }
            p = p->next;
        }
        R = R->next;
    }
    return nullptr;
}

int countHeroRoleStatus(adrRole role, int status) {
    int n = 0;
    adrHero pRole = role->child.first;
    while (pRole != nullptr) {
        if (pRole->info.status == status) {
            n++;
        }
        pRole = pRole->next;
    }
    return n;
}

int countHeroStatus(ListRole listRole, int status) {
    int n = 0;
    adrRole pRole = listRole.first;
    while (pRole != nullptr) {
        n += countHeroRoleStatus(pRole, status);
        pRole = pRole->next;
    }
    return n;
}

void showAllHero(ListRole listRole) {
    adrRole pRole = listRole.first;
    while (pRole != nullptr) {
        cout << "\n[" << pRole->info.name << " - lane " << pRole->info.lane << "]" << endl;
        adrHero p = pRole->child.first;
        if (p == nullptr) {
            cout << "   (belum ada hero)" << endl;
        }
        while (p != nullptr) {
            cout << "   " << p->info.id << " - " << p->info.name
                 << " (" << statusToString(p->info) << ")" << endl;
            p = p->next;
        }
        pRole = pRole->next;
    }
}
void showAvailableHero(ListRole listRole) {
    adrRole pRole = listRole.first;
    while (pRole != nullptr) {
        cout << "  " << pRole->info.name << ": ";
        adrHero pHero = pRole->child.first;
        bool ada = false;
        while (pHero != nullptr) {
            if (pHero->info.status == STATUS_AVAILABLE) {
                if (ada) cout << ", ";
                cout << pHero->info.id << "-" << pHero->info.name;
                ada = true;
            }
            pHero = pHero->next;
        }
        if (!ada) cout << "(habis)";
        cout << endl;
        pRole = pRole->next;
    }
}

void searchHero(ListRole listRole, string keyword) {
    int jumlah = 0;
    adrRole pRole = listRole.first;
    while (pRole != nullptr) {
        adrHero pHero = pRole->child.first;
        while (pHero != nullptr) {
            if (searchText(pHero->info.name, keyword)) {
                cout << "  " << pHero->info.id << " - " << pHero->info.name
                     << " | Role: " << pHero->info.role
                     << " | Status: " << statusToString(pHero->info) << endl;
                jumlah++;
            }
            pHero = pHero->next;
        }
        pRole = pRole->next;
    }
    if (jumlah == 0) {
        cout << "  Tidak ada hero yang cocok dengan \"" << keyword << "\"." << endl;
    } else {
        cout << "  Ditemukan " << jumlah << " hero." << endl;
    }
}


string statusToString(Hero hero) {
    if (hero.status == STATUS_BAN) {
        return string("DI-BAN Tim ") + hero.tim;
    } else if (hero.status == STATUS_PICK) {
        return string("DIPICK Tim ") + hero.tim;
    }
    return "tersedia";
}

string toLowerCase(string s) {
    for (int i = 0; i < (int)s.length(); i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') {
            s[i] = s[i] - 'A' + 'a';
        }
    }
    return s;
}


bool searchText(string text, string keyword) {
    text = toLowerCase(text);
    keyword = toLowerCase(keyword);
    int n = text.length();
    int m = keyword.length();
    if (m == 0) return true;
    for (int i = 0; i + m <= n; i++) {
        int j = 0;
        while (j < m && text[i + j] == keyword[j]) {
            j++;
        }
        if (j == m) return true;
    }
    return false;
}
