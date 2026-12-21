#include <iostream>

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

int main()
{
    int pilih;

    do {
        cout << "\n=========================================" << endl;
        cout << "   MOBILE LEGENDS - DRAFT PICK" << endl;
        cout << "=========================================" << endl;
        cout << "0. Keluar" << endl;
        cout << "1. Lihat Semua Hero" << endl;
        pilih = bacaAngka("Pilihan: ");

        string pesan;
        switch (pilih) {
        case 1:
            break;
        case 0:
            cout << "Good By...." << endl;
            break;
        default:
            cout << "Pilihan tidak valid." << endl;
        }
    } while (pilih != 0);
}
