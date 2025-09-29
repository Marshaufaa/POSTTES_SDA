#include <iostream>
#include <string>
#include <algorithm> 
#include <sstream>   

using namespace std;

const string NIM = "116";

struct JadwalPenerbangan {
    string kodePenerbangan;
    string tujuan;
    string status;
    JadwalPenerbangan* next;
    JadwalPenerbangan* prev; 
};

JadwalPenerbangan* head = nullptr;
JadwalPenerbangan* tail = nullptr; // ditambahin buat double linked list

void tampilkanMenu();
void tambahJadwal();
void sisipkanJadwal();
void hapusJadwalAwal();
void updateStatus();
void tampilkanSemuaJadwal();
void tampilkanSemuaJadwalDariBelakang(); 
void tampilkanDetailJadwal();             
string buatKodePenerbangan();
int hitungJumlahNode();
int getPosisiSisip();
string toLower(string str); 

int counterKodePenerbangan = 0;

int main() {
    int pilihan;

    do {
        tampilkanMenu();
        cout << "Pilih menu: ";
        if (!(cin >> pilihan)) {
            cout << "Input tidak valid. Silakan masukkan angka." << endl;
            cin.clear(); 
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); 
            pilihan = -1; 
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // untuk buang sisa data yg ga kepake

        switch (pilihan) {
            case 1:
                tambahJadwal();
                break;
            case 2:
                sisipkanJadwal();
                break;
            case 3:
                hapusJadwalAwal();
                break;
            case 4:
                updateStatus();
                break;
            case 5:
                tampilkanSemuaJadwal();
                break;
            case 6:
                tampilkanSemuaJadwalDariBelakang();
                break;
            case 7:
                tampilkanDetailJadwal();
                break;
            case 0:
                cout << "Terima kasih telah menggunakan sistem penerbangan ini." << endl;
                break;
            default:
                cout << "Pilihan tidak valid. Silakan coba lagi." << endl;
        }
        cout << endl;
    } while (pilihan != 0);

    JadwalPenerbangan* current = head;
    while (current != nullptr) {
        JadwalPenerbangan* nextNode = current->next;
        delete current;
        current = nextNode;
    }
    head = nullptr;
    tail = nullptr;

    return 0;
}

// menu
void tampilkanMenu() {
    cout << "+------------------------------------------------------------+" << endl;
    cout << "|                 FLIGHT SCHEDULE SYSTEM                     |" << endl;
    cout << "|              [NAMA ANDA - " << NIM << "]                   |" << endl;
    cout << "+------------------------------------------------------------+" << endl;
    cout << "| 1. Tambah Jadwal Penerbangan (Akhir)                       |" << endl;
    cout << "| 2. Sisipkan Jadwal Penerbangan                             |" << endl;
    cout << "| 3. Hapus Jadwal Paling Awal                                |" << endl;
    cout << "| 4. Update Status Penerbangan                               |" << endl;
    cout << "| 5. Tampilkan Semua Jadwal (Depan -> Belakang)              |" << endl;
    cout << "| 6. Tampilkan Semua Jadwal (Belakang -> Depan)              |" << endl; 
    cout << "| 7. Tampilkan Detail Jadwal (Kode/Tujuan)                   |" << endl; 
    cout << "| 0. Keluar                                                  |" << endl;
    cout << "+------------------------------------------------------------+" << endl;
}

// kode nama penerbangan yg unik
string buatKodePenerbangan() {
    string kodeDasar = "JT-" + NIM;
    return kodeDasar + "-" + to_string(++counterKodePenerbangan);
}

// untuk nambahin jadwal diakhir list (DOUBLE LINKED LIST)
void tambahJadwal() {
    JadwalPenerbangan* baru = new JadwalPenerbangan();
    baru->kodePenerbangan = buatKodePenerbangan();

    cout << "Masukkan Tujuan: ";
    getline(cin, baru->tujuan);
    cout << "Masukkan Status (contoh: Tepat Waktu, Terlambat, Naik Pesawat): ";
    getline(cin, baru->status);

    baru->next = nullptr;
    baru->prev = nullptr; 

    if (head == nullptr) {
        head = baru;
        tail = baru; 
    } else {
        tail->next = baru;
        baru->prev = tail; 
        tail = baru;       
    }
    cout << "Jadwal berhasil ditambahkan di akhir dengan kode: " << baru->kodePenerbangan << endl;
}

// untuk ngitung jumlah node dalam list
int hitungJumlahNode() {
    int count = 0;
    JadwalPenerbangan* temp = head;
    while (temp != nullptr) {
        count++;
        temp = temp->next;
    }
    return count;
}

// untuk mendapatkan posisi sisip berdasarkan nim
int getPosisiSisip() {
    int lastDigit = stoi(NIM) % 10;
    if (lastDigit == 0) {
        return 2; 
    } else {
        return lastDigit + 1; 
    }
}

void sisipkanJadwal() {
    int posisiSisip = getPosisiSisip();
    int jumlahNode = hitungJumlahNode();

    if (posisiSisip > jumlahNode + 1 || posisiSisip <= 0) {
        cout << "Posisi sisip (" << posisiSisip << ") tidak valid karena melebihi jumlah jadwal saat ini (" << jumlahNode << ")." << endl;
        return;
    }

    JadwalPenerbangan* baru = new JadwalPenerbangan();
    baru->kodePenerbangan = buatKodePenerbangan();

    cout << "Masukkan Tujuan: ";
    getline(cin, baru->tujuan);
    cout << "Masukkan Status (contoh: Tepat Waktu, Terlambat, Naik Pesawat): ";
    getline(cin, baru->status);

    baru->next = nullptr;
    baru->prev = nullptr;

    if (posisiSisip == 1) { 
        baru->next = head;
        if (head != nullptr) {
            head->prev = baru;
        } else {
            tail = baru; 
        }
        head = baru;
    } else if (posisiSisip == jumlahNode + 1) { 
        if (tail != nullptr) {
            tail->next = baru;
            baru->prev = tail;
        } else { 
            head = baru;
        }
        tail = baru;
    } else { 
        JadwalPenerbangan* temp = head;
        for (int i = 1; i < posisiSisip - 1; i++) {
            temp = temp->next;
        }
        
        baru->next = temp->next;
        baru->prev = temp;
        
        if (temp->next != nullptr) {
            temp->next->prev = baru; 
        }
        temp->next = baru;       
    }

    cout << "Jadwal berhasil disisipkan di posisi " << posisiSisip << " dengan kode: " << baru->kodePenerbangan << endl;
}

void hapusJadwalAwal() {
    if (head == nullptr) {
        cout << "Daftar jadwal kosong, tidak ada yang bisa dihapus." << endl;
        return;
    }

    JadwalPenerbangan* temp = head;
    head = head->next; 
    
    if (head != nullptr) {
        head->prev = nullptr; 
    } else {
        tail = nullptr; 
    }

    cout << "Jadwal dengan kode " << temp->kodePenerbangan << " berhasil dihapus." << endl;
    delete temp;
}

// untuk perbarui status penerbangan
void updateStatus() {
    if (head == nullptr) {
        cout << "Daftar jadwal kosong." << endl;
        return;
    }

    string kode;
    cout << "Masukkan kode penerbangan yang akan diupdate: ";
    getline(cin, kode);

    JadwalPenerbangan* temp = head;
    while (temp != nullptr && temp->kodePenerbangan != kode) {
        temp = temp->next;
    }

    if (temp == nullptr) {
        cout << "Kode penerbangan tidak ditemukan." << endl;
    } else {
        string statusBaru;
        cout << "Masukkan status baru: ";
        getline(cin, statusBaru);
        temp->status = statusBaru;
        cout << "Status untuk kode penerbangan " << kode << " berhasil diperbarui menjadi: " << statusBaru << endl;
    }
}

void tampilkanSemuaJadwal() {
    if (head == nullptr) {
        cout << "Daftar jadwal kosong." << endl;
        return;
    }

    JadwalPenerbangan* temp = head;
    cout << "=== DAFTAR JADWAL PENERBANGAN (DEPAN KE BELAKANG) ===" << endl;
    int counter = 1;
    while (temp != nullptr) {
        cout << "No.             : " << counter++ << endl;
        cout << "Kode Penerbangan: " << temp->kodePenerbangan << endl;
        cout << "Tujuan          : " << temp->tujuan << endl;
        cout << "Status          : " << temp->status << endl;
        cout << "-------------------------------" << endl;
        temp = temp->next;
    }
}

//  bagian transversalnya
void tampilkanSemuaJadwalDariBelakang() {
    if (tail == nullptr) {
        cout << "Daftar jadwal kosong." << endl;
        return;
    }

    JadwalPenerbangan* temp = tail;
    cout << "=== DAFTAR JADWAL PENERBANGAN (BELAKANG KE DEPAN) ===" << endl;
    int counter = hitungJumlahNode();
    while (temp != nullptr) {
        cout << "No.             : " << counter-- << endl;
        cout << "Kode Penerbangan: " << temp->kodePenerbangan << endl;
        cout << "Tujuan          : " << temp->tujuan << endl;
        cout << "Status          : " << temp->status << endl;
        cout << "-------------------------------" << endl;
        temp = temp->prev; 
    }
}

string toLower(string str) {
    transform(str.begin(), str.end(), str.begin(), ::tolower);
    return str;
}

void tampilkanDetailJadwal() {
    if (head == nullptr) {
        cout << "Daftar jadwal kosong." << endl;
        return;
    }

    string inputPencarian;
    cout << "Masukkan Kode Penerbangan atau Tujuan (pencarian tidak case-sensitive untuk Tujuan): ";
    getline(cin, inputPencarian);

    bool ditemukan = false;
    JadwalPenerbangan* temp = head;
    string inputPencarianLower = toLower(inputPencarian);

    cout << "=== HASIL PENCARIAN JADWAL ===" << endl;

    while (temp != nullptr) {
        if (temp->kodePenerbangan == inputPencarian || toLower(temp->tujuan).find(inputPencarianLower) != string::npos) {
            cout << "Kode Penerbangan: " << temp->kodePenerbangan << endl;
            cout << "Tujuan          : " << temp->tujuan << endl;
            cout << "Status          : " << temp->status << endl;
            cout << "-------------------------------" << endl;
            ditemukan = true;
        }
        temp = temp->next;
    }

    if (!ditemukan) {
        cout << "Tidak ditemukan jadwal yang sesuai dengan '" << inputPencarian << "'." << endl;
    }
}