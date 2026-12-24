#include <iostream>
#include "draft.h"
#include <cstdlib>
#include <ctime>

using namespace std;

// membaca angka dan mengulang jika input bukan angka
int bacaAngka(string prompt) {
    int n;
    cout << prompt;
    while (!(cin >> n)) { // gagal jika input bukan angka
        if (cin.eof()) exit(0); // input habis, tutup program
        cin.clear();
        cin.ignore(1000, '\n'); // hapus input yang salah
        cout << "Input harus berupa angka." << endl << prompt;
    }
    cin.ignore(1000, '\n'); // hapus sisa baris (new line)
    return n;
}

string bacaBaris(string prompt) {
    string s;
    cout << prompt;
    if (!getline(cin, s)) {
        cout << "\nInput berakhir. Program ditutup." << endl;
        exit(0);
    }
    return s;
}

void menuSearchHero(ListRole listRole) {
    string keyword = bacaBaris("Masukkan nama / potongan nama hero: ");
    cout << "\nHasil pencarian:" << endl;
    searchHero(listRole, keyword);
}

void menuTambahHero(ListRole &listRole, Draft &draft) {
    // untuk mencegah muncul hero baru saat draft sudah dimulai
    if (draft.started) {
        cout << "Daftar hero tidak bisa diubah saat draft berlangsung. Reset draft terlebih dahulu." << endl;
        return;
    }
    cout << "\nPilih role:" << endl;
    int i = 1;
    adrRole pRole = listRole.first;
    while (pRole != nullptr) {
        cout << "  " << i << ". " << pRole->info.name << endl;
        i++;
        pRole = pRole->next;
    }

    int pilih = bacaAngka("Nomor role: ");
    pRole = listRole.first;
    for (int k = 1; k < pilih && pRole != nullptr; k++) {
        pRole = pRole->next;
    }
    if (pilih < 1 || pRole == nullptr) {
        cout << "Role tidak valid." << endl;
        return;
    }
    int id = bacaAngka("ID Hero   : ");
    string name = bacaBaris("Nama Hero : ");
    if (name == "") {
        cout << "Nama hero tidak boleh kosong." << endl;
        return;
    }
    bool ok;
    string pesan;
    addHero(listRole, pRole->info.name, id, name, ok, pesan);
    cout << pesan << endl;
}

void menuHapusHero(ListRole &listRole, Draft &draft) {
    // untuk mencegah hero yg sudah dipick/ban dihapus saat draft sudah dimulai
    if (draft.started) {
        cout << "Daftar hero tidak bisa diubah saat draft berlangsung. Reset draft terlebih dahulu." << endl;
        return;
    }
    int id = bacaAngka("ID hero yang akan dihapus: ");
    string msg;
    removeHero(listRole, id, msg);
    cout << msg << endl;
}

void menuDraft(Draft &draft, ListRole &listRole) {
    while (true) {
        if (draftEnded(draft)) {
            showFinalResult(draft, listRole);
            return;
        }

        adrGiliran g = front(draft.urutan);
        Tim *T = timFromCode(draft, g->info.tim);

        cout << "\n==================================================" << endl;
        cout << " DRAFT PICK - Giliran " << g->info.nomor << "/" << draft.totalGiliran
             << " [" << g->info.fase << "]" << endl;
        cout << " >> Tim " << T->code << " (" << T->name << ") : " << g->info.aksi << " HERO" << endl;
        cout << "==================================================" << endl;
        cout << " Tim A Ban : "; showChoice(draft.timA.ban);  cout << endl;
        cout << " Tim A Pick: "; showChoice(draft.timA.pick); cout << endl;
        cout << " Tim B Ban : "; showChoice(draft.timB.ban);  cout << endl;
        cout << " Tim B Pick: "; showChoice(draft.timB.pick); cout << endl;
        cout << "--------------------------------------------------" << endl;
        cout << "1. " << (g->info.aksi == "BAN" ? "Ban" : "Pick") << " Hero (masukkan ID)" << endl;
        cout << "2. Lihat Hero Tersedia" << endl;
        cout << "3. Cari Hero" << endl;
        cout << "4. Lihat Urutan Giliran" << endl;
        cout << "5. Cek Komposisi Tim " << T->code << endl;
        cout << "6. Waktu Habis (timeout)" << endl;
        cout << "0. Jeda & Kembali ke Menu Utama" << endl;

        int pilih = bacaAngka("Pilihan: ");
        string pesan;
        if (pilih == 1) {
            int id = bacaAngka("ID Hero: ");
            prosesGiliran(draft, listRole, id, pesan);
            cout << pesan << endl;
        } else if (pilih == 2) {
            cout << "\nHero tersedia (ID-Nama):" << endl;
            showAvailableHero(listRole);
        } else if (pilih == 3) {
            menuSearchHero(listRole);
        } else if (pilih == 4) {
            cout << "\nUrutan giliran tersisa (" << sizeQueue(draft.urutan) << "):" << endl;
            printQueue(draft.urutan);
        } else if (pilih == 5) {
            checkComposisiTim(*T, listRole, true);
        } else if (pilih == 6) {
            timeoutGiliran(draft, listRole, pesan);
            cout << pesan << endl;
        } else if (pilih == 0) {
            return;
        } else {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}

void defineRole(ListRole &listRole, string role, string lane) {
    insertLastRole(listRole, allocateRole(role, lane));
}

void defineHero(ListRole &listRole, string role, int id, string name) {
    bool ok;
    string pesan;
    addHero(listRole, role, id, name, ok, pesan);
}

void initData(ListRole &listRole) {
    defineRole(listRole, "Tank",     "Roam");
    defineRole(listRole, "Fighter",  "EXP");
    defineRole(listRole, "Assassin", "Jungle");
    defineRole(listRole, "Mage",     "Mid");
    defineRole(listRole, "Marksman", "Gold");
    defineRole(listRole, "Support",  "Roam");

    defineHero(listRole, "Tank", 101, "Tigreal");
    defineHero(listRole, "Tank", 102, "Franco");
    defineHero(listRole, "Tank", 103, "Johnson");
    defineHero(listRole, "Tank", 104, "Atlas");
    defineHero(listRole, "Tank", 105, "Khufra");

    defineHero(listRole, "Fighter", 201, "Chou");
    defineHero(listRole, "Fighter", 202, "Yu Zhong");
    defineHero(listRole, "Fighter", 203, "Paquito");
    defineHero(listRole, "Fighter", 204, "Esmeralda");
    defineHero(listRole, "Fighter", 205, "Freya");

    defineHero(listRole, "Assassin", 301, "Ling");
    defineHero(listRole, "Assassin", 302, "Fanny");
    defineHero(listRole, "Assassin", 303, "Lancelot");
    defineHero(listRole, "Assassin", 304, "Hayabusa");
    defineHero(listRole, "Assassin", 305, "Gusion");

    defineHero(listRole, "Mage", 401, "Kagura");
    defineHero(listRole, "Mage", 402, "Valentina");
    defineHero(listRole, "Mage", 403, "Pharsa");
    defineHero(listRole, "Mage", 404, "Lunox");
    defineHero(listRole, "Mage", 405, "Yve");

    defineHero(listRole, "Marksman", 501, "Beatrix");
    defineHero(listRole, "Marksman", 502, "Brody");
    defineHero(listRole, "Marksman", 503, "Claude");
    defineHero(listRole, "Marksman", 504, "Wanwan");
    defineHero(listRole, "Marksman", 505, "Granger");

    defineHero(listRole, "Support", 601, "Estes");
    defineHero(listRole, "Support", 602, "Angela");
    defineHero(listRole, "Support", 603, "Rafaela");
    defineHero(listRole, "Support", 604, "Mathilda");
    defineHero(listRole, "Support", 605, "Floryn");
}


int main()
{
    srand(time(0));

    ListRole listRole;
    createListRole(listRole);
    initData(listRole);

    Draft draft;
    initDraft(draft);

    int pilih;

    do {
        cout << "\n=========================================" << endl;
        cout << "   MOBILE LEGENDS - DRAFT PICK" << endl;
        cout << "=========================================" << endl;
        cout << "0. Keluar" << endl;
        cout << "1. Lihat Semua Hero" << endl;
        cout << "2. Cari Hero" << endl;
        cout << "3. Tambah Hero" << endl;
        cout << "4. Hapus Hero" << endl;

        if (draftEnded(draft)) {
            cout << "5. Draft Pick (sudah selesai)" << endl;
        } else if (draft.started) {
            cout << "5. Lanjutkan Draft Pick" << endl;
        } else {
            cout << "5. Mulai Draft Pick" << endl;
        }

        cout << "6. Lihat Status Draft" << endl;
        cout << "7. Cek Komposisi Tim" << endl;
        cout << "8. Reset Draft" << endl;

        pilih = bacaAngka("Pilihan: ");

        switch (pilih) {
        case 1:
            showAllHero(listRole);
            cout << "\nTotal: " << countHeroStatus(listRole, STATUS_AVAILABLE) << " tersedia, "
                 << countHeroStatus(listRole, STATUS_BAN) << " di-ban, "
                 << countHeroStatus(listRole, STATUS_PICK) << " dipick." << endl;
            break;
        case 2:
            menuSearchHero(listRole);
            break;
        case 3:
            menuTambahHero(listRole, draft);
            break;
        case 4:
            menuHapusHero(listRole, draft);
            break;
        case 5:
            menuDraft(draft, listRole);
            break;
        case 6:
            showStatusDraft(draft);
            break;
        case 7:
            checkComposisiTim(draft.timA, listRole, !draftEnded(draft));
            checkComposisiTim(draft.timB, listRole, !draftEnded(draft));
            break;
        case 8:
            resetDraft(draft, listRole);
            cout << "Draft telah direset. Semua hero kembali tersedia." << endl;
            break;
        case 0:
            cout << "Good By...." << endl;
            break;
        default:
            cout << "Pilihan tidak valid." << endl;
        }
    } while (pilih != 0);
}
