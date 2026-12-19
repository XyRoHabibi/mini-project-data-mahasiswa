// Mini Project Data Mahasiswa
// Sorting   : Selection Sort (berdasarkan Nilai atau NIM)
// Searching : Binary Search (berdasarkan NIM)
#include <iostream>
#include <iomanip>
#include <string>
using namespace std;

const int MAKS_DATA = 50;

// Struktur data mahasiswa
struct Mahasiswa {
    string nim;
    string nama;
    double nilai;
};

// Menampilkan judul setiap menu
void tampilJudul(string judul) {
    cout << "\n==================================================" << endl;
    cout << "  " << judul << endl;
    cout << "==================================================" << endl;
}

// NIM harus 11 karakter dan semuanya angka
bool nimValid(string nim) {
    if (nim.length() != 11) {
        return false;
    }
    for (int i = 0; i < 11; i++) {
        if (nim[i] < '0' || nim[i] > '9') {
            return false;
        }
    }
    return true;
}

// Memeriksa apakah NIM sudah terdaftar
bool nimSudahAda(Mahasiswa data[], int jumlah, string nim) {
    for (int i = 0; i < jumlah; i++) {
        if (data[i].nim == nim) {
            return true;
        }
    }
    return false;
}

// Nilai harus berupa angka 0 sampai 100, boleh memakai satu titik desimal,
// paling panjang 6 karakter (contoh: 100.00)
bool nilaiValid(string teks) {
    int panjang = teks.length();
    int jumlahAngka = 0;
    int jumlahTitik = 0;

    for (int i = 0; i < panjang; i++) {
        if (teks[i] >= '0' && teks[i] <= '9') {
            jumlahAngka++;
        } else if (teks[i] == '.') {
            jumlahTitik++;
        } else {
            return false;
        }
    }

    if (jumlahAngka == 0 || jumlahTitik > 1 || panjang > 6) {
        return false;
    }
    return stod(teks) <= 100;
}

// Menu 1: menambah data mahasiswa
void tambahData(Mahasiswa data[], int &jumlah) {
    string nim, nama, nilai;
    bool valid;

    tampilJudul("TAMBAH DATA MAHASISWA");

    if (jumlah >= MAKS_DATA) {
        cout << "Data mahasiswa sudah penuh." << endl;
        return;
    }

    // Input NIM, diulang sampai valid
    do {
        valid = true;
        cout << "Masukkan NIM   : ";
        getline(cin, nim);
        if (!nimValid(nim)) {
            cout << "NIM harus 11 digit angka." << endl;
            valid = false;
        } else if (nimSudahAda(data, jumlah, nim)) {
            cout << "NIM sudah terdaftar." << endl;
            valid = false;
        }
    } while (!valid);

    // Input nama, diulang sampai valid
    do {
        valid = true;
        cout << "Masukkan Nama  : ";
        getline(cin, nama);
        if (nama == "" || nama[0] == ' ') {
            cout << "Nama tidak boleh kosong atau diawali spasi." << endl;
            valid = false;
        }
    } while (!valid);

    // Input nilai, diulang sampai valid
    do {
        valid = true;
        cout << "Masukkan Nilai : ";
        getline(cin, nilai);
        if (!nilaiValid(nilai)) {
            cout << "Nilai harus berupa angka 0 - 100." << endl;
            valid = false;
        }
    } while (!valid);

    data[jumlah].nim = nim;
    data[jumlah].nama = nama;
    data[jumlah].nilai = stod(nilai);
    jumlah++;

    cout << "\nData mahasiswa berhasil ditambahkan." << endl;
}

// Menu 2: menampilkan seluruh data mahasiswa
void tampilData(Mahasiswa data[], int jumlah) {
    tampilJudul("DATA MAHASISWA (NIM | NILAI | NAMA)");

    if (jumlah == 0) {
        cout << "Data mahasiswa masih kosong." << endl;
        return;
    }

    for (int i = 0; i < jumlah; i++) {
        cout << i + 1 << ". " << data[i].nim
             << " | " << data[i].nilai
             << " | " << data[i].nama << endl;
    }
    cout << "Jumlah data: " << jumlah << endl;
}

// Selection Sort berdasarkan nilai, dari tertinggi ke terendah
int sortNilai(Mahasiswa data[], int jumlah) {
    int perbandingan = 0;

    for (int i = 0; i < jumlah - 1; i++) {
        int indeksMaks = i;
        for (int j = i + 1; j < jumlah; j++) {
            perbandingan++;
            if (data[j].nilai > data[indeksMaks].nilai) {
                indeksMaks = j;
            }
        }
        Mahasiswa temp = data[i];
        data[i] = data[indeksMaks];
        data[indeksMaks] = temp;
    }
    return perbandingan;
}

// Selection Sort berdasarkan NIM, dari terkecil ke terbesar
int sortNIM(Mahasiswa data[], int jumlah) {
    int perbandingan = 0;

    for (int i = 0; i < jumlah - 1; i++) {
        int indeksMin = i;
        for (int j = i + 1; j < jumlah; j++) {
            perbandingan++;
            if (data[j].nim < data[indeksMin].nim) {
                indeksMin = j;
            }
        }
        Mahasiswa temp = data[i];
        data[i] = data[indeksMin];
        data[indeksMin] = temp;
    }
    return perbandingan;
}

// Menu 3: mengurutkan data mahasiswa
void urutkanData(Mahasiswa data[], int jumlah) {
    string pilihan;
    int perbandingan;

    tampilJudul("URUTKAN DATA MAHASISWA");

    if (jumlah == 0) {
        cout << "Data mahasiswa masih kosong." << endl;
        return;
    }

    cout << "1. Berdasarkan Nilai (tertinggi ke terendah)" << endl;
    cout << "2. Berdasarkan NIM (terkecil ke terbesar)" << endl;
    cout << "Pilih urutan : ";
    getline(cin, pilihan);

    if (pilihan == "1") {
        perbandingan = sortNilai(data, jumlah);
    } else if (pilihan == "2") {
        perbandingan = sortNIM(data, jumlah);
    } else {
        cout << "Pilihan urutan tidak valid." << endl;
        return;
    }

    tampilData(data, jumlah);
    cout << "Jumlah perbandingan: " << perbandingan << endl;
}

// Binary Search berdasarkan NIM, data harus sudah terurut menurut NIM
int binarySearch(Mahasiswa data[], int jumlah, string target, int &langkah) {
    int low = 0;
    int high = jumlah - 1;
    langkah = 0;

    while (low <= high) {
        int mid = (low + high) / 2;
        langkah++;

        if (data[mid].nim == target) {
            return mid;
        } else if (data[mid].nim < target) {
            low = mid + 1;
        } else {
            high = mid - 1;
        }
    }
    return -1;
}

// Menu 4: mencari mahasiswa berdasarkan NIM
void cariData(Mahasiswa data[], int jumlah) {
    Mahasiswa salinan[MAKS_DATA];
    string target;
    int posisi, langkah;

    tampilJudul("CARI MAHASISWA BERDASARKAN NIM");

    if (jumlah == 0) {
        cout << "Data mahasiswa masih kosong." << endl;
        return;
    }

    cout << "Masukkan NIM yang dicari : ";
    getline(cin, target);
    if (!nimValid(target)) {
        cout << "NIM harus 11 digit angka." << endl;
        return;
    }

    // Data disalin lalu diurutkan menurut NIM, supaya syarat Binary Search
    // terpenuhi dan urutan data asli tidak berubah
    for (int i = 0; i < jumlah; i++) {
        salinan[i] = data[i];
    }
    sortNIM(salinan, jumlah);

    posisi = binarySearch(salinan, jumlah, target, langkah);

    if (posisi != -1) {
        cout << "\nData ditemukan" << endl;
        cout << "NIM   : " << salinan[posisi].nim << endl;
        cout << "Nama  : " << salinan[posisi].nama << endl;
        cout << "Nilai : " << salinan[posisi].nilai << endl;
    } else {
        cout << "\nData mahasiswa tidak ditemukan." << endl;
    }
    cout << "Jumlah langkah pencarian: " << langkah << endl;
}

int main() {
    Mahasiswa data[MAKS_DATA];
    int jumlah = 0;
    string pilihan;

    cout << fixed << setprecision(2);

    do {
        tampilJudul("MINI PROJECT DATA MAHASISWA");
        cout << "1. Tambah Data Mahasiswa" << endl;
        cout << "2. Tampilkan Data Mahasiswa" << endl;
        cout << "3. Urutkan Data Mahasiswa" << endl;
        cout << "4. Cari Mahasiswa Berdasarkan NIM" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilih menu : ";
        getline(cin, pilihan);

        if (pilihan == "1") {
            tambahData(data, jumlah);
        } else if (pilihan == "2") {
            tampilData(data, jumlah);
        } else if (pilihan == "3") {
            urutkanData(data, jumlah);
        } else if (pilihan == "4") {
            cariData(data, jumlah);
        } else if (pilihan == "0") {
            cout << "\nProgram selesai." << endl;
        } else {
            cout << "\nPilihan menu tidak valid." << endl;
        }
    } while (pilihan != "0");

    return 0;
}
