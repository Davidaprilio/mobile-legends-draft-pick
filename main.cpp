#include <iostream>
#include "hero.h"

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

void menuTambahHero(ListRole &listRole) {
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

void menuHapusHero(ListRole &listRole) {
    int id = bacaAngka("ID hero yang akan dihapus: ");
    string msg;
    removeHero(listRole, id, msg);
    cout << msg << endl;
}


void defineRole(ListRole &listRole, string role, string lane) {
    insertLastRole(listRole, allocateRole(role, lane));
}

void initData(ListRole &listRole) {
    defineRole(listRole, "Tank",     "Roam");
    defineRole(listRole, "Fighter",  "EXP");
    defineRole(listRole, "Assassin", "Jungle");
    defineRole(listRole, "Mage",     "Mid");
    defineRole(listRole, "Marksman", "Gold");
    defineRole(listRole, "Support",  "Roam");
}


int main()
{
    ListRole listRole;
    createListRole(listRole);
    initData(listRole);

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
            menuTambahHero(listRole);
            break;
        case 4:
            menuHapusHero(listRole);
            break;
        case 0:
            cout << "Good By...." << endl;
            break;
        default:
            cout << "Pilihan tidak valid." << endl;
        }
    } while (pilih != 0);
}
