#include <iostream>
#include <string>
#include <limits>
using namespace std;

// ====== Model Data ======
struct Pasien {
    string id;
    string nama;
    Pasien* next;
    Pasien(string i, string n) : id(i), nama(n), next(nullptr) {}
};

struct Riwayat {
    string id;
    string nama;
    string penyakit;
    long long biaya;
    Riwayat* next;
    Riwayat(string i, string n, string p, long long b)
        : id(i), nama(n), penyakit(p), biaya(b), next(nullptr) {}
};

// ====== Global Head/Tail ======
Pasien* headQ = nullptr;
Pasien* tailQ = nullptr;

Riwayat* headR = nullptr;
Riwayat* tailR = nullptr;

// ====== Util ======
void clearInput() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

bool idExistInQueue(const string& id) {
    for (Pasien* p = headQ; p != nullptr; p = p->next)
        if (p->id == id) return true;
    return false;
}
bool idExistInHistory(const string& id) {
    for (Riwayat* r = headR; r != nullptr; r = r->next)
        if (r->id == id) return true;
    return false;
}

// ====== Fitur Antrean ======
void tambahPasien() {
    cout << "\n=== Tambah Pasien ===\n";
    cout << "ID    : ";
    string id; getline(cin, id);
    cout << "Nama  : ";
    string nama; getline(cin, nama);

    if (id.empty() || nama.empty()) {
        cout << ">> ID/Nama tidak boleh kosong.\n";
        return;
    }
    if (idExistInQueue(id) || idExistInHistory(id)) {
        cout << ">> Gagal: ID sudah ada di antrean/riwayat.\n";
        return;
    }

    Pasien* np = new Pasien(id, nama);
    if (!headQ) headQ = tailQ = np;
    else { tailQ->next = np; tailQ = np; }

    cout << ">> Berhasil menambahkan: [" << id << "] " << nama << "\n";
}

void panggilPasien() {
    cout << "\n=== Panggil Pasien ===\n";
    if (!headQ) {
        cout << ">> Antrean kosong.\n";
        return;
    }
    Pasien* front = headQ;
    cout << "Memanggil: [" << front->id << "] " << front->nama << "\n";
    cout << "Masukkan penyakit: ";
    string penyakit; getline(cin, penyakit);

    cout << "Masukkan biaya (angka): ";
    long long biaya = 0;
    if (!(cin >> biaya)) {
        cout << ">> Input biaya tidak valid.\n";
        clearInput();
        return;
    }
    clearInput();

    // pop dari queue
    headQ = headQ->next;
    if (!headQ) tailQ = nullptr;

    // push ke riwayat (belakang)
    Riwayat* nr = new Riwayat(front->id, front->nama, penyakit, biaya);
    if (!headR) headR = tailR = nr;
    else { tailR->next = nr; tailR = nr; }

    delete front;
    cout << ">> Pasien dipindah ke riwayat.\n";
}

void lihatAntrean() {
    cout << "\n=== Daftar Antrean ===\n";
    if (!headQ) { cout << "Antrean kosong.\n"; return; }
    for (Pasien* p = headQ; p != nullptr; p = p->next)
        cout << "[" << p->id << "] " << p->nama << "\n";
}

void lihatRiwayat() {
    cout << "\n=== Riwayat Pasien ===\n";
    if (!headR) { cout << "Belum ada pasien dalam riwayat.\n"; return; }
    long long total = 0;
    for (Riwayat* r = headR; r != nullptr; r = r->next) {
        cout << "[" << r->id << "] " << r->nama
             << " | Penyakit: " << r->penyakit
             << " | Biaya: " << r->biaya << "\n";
        total += r->biaya;
    }
    cout << "Total biaya: " << total << "\n";
}

// ====== Menu ======
void printMenu() {
    cout << "\n=====================================\n";
    cout << "  Sistem Antrean Pasien (C++) — CLI  \n";
    cout << "=====================================\n";
    cout << "1) Tambah Pasien\n";
    cout << "2) Panggil Pasien\n";
    cout << "3) Lihat Antrean\n";
    cout << "4) Lihat Riwayat & Total Biaya\n";
    cout << "0) Keluar\n";
    cout << "Pilih: ";
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    while (true) {
        printMenu();
        int pilih;
        if (!(cin >> pilih)) { clearInput(); continue; }
        clearInput();

        if (pilih == 0) {
            cout << "Terima kasih. Bye!\n";
            break;
        }
        switch (pilih) {
            case 1: tambahPasien(); break;
            case 2: panggilPasien(); break;
            case 3: lihatAntrean(); break;
            case 4: lihatRiwayat(); break;
            default: cout << "Menu tidak valid.\n";
        }
    }
    return 0;
}
