// Mini Project Data Mahasiswa
// Sorting   : Selection Sort (berdasarkan Nilai atau NIM)
// Searching : Binary Search (berdasarkan NIM)
#include <iostream>
#include <iomanip>
#include <string>
#include <windows.h>
using namespace std;

const int HIJAU  = 10;
const int CYAN   = 11;
const int MERAH  = 12;
const int KUNING = 14;
const int NORMAL = 7;

// Mengubah warna teks
void warna(int kode) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), kode);
}

// Menampilkan satu baris pesan berwarna
void pesan(string teks, int kode) {
    warna(kode);
    cout << teks << endl;
    warna(NORMAL);
}

const int LEBAR = 50;   // lebar bagian dalam kotak

// Membuat garis kotak
void garis(char karakter) {
    pesan("  +" + string(LEBAR, karakter) + "+", CYAN);
}

// Teks di tengah kotak
void barisTengah(string teks) {
    int kiri = (LEBAR - (int)teks.length()) / 2;
    int kanan = LEBAR - (int)teks.length() - kiri;
    warna(CYAN);
    cout << "  |";
    warna(KUNING);
    cout << string(kiri, ' ') << teks << string(kanan, ' ');
    warna(CYAN);
    cout << "|" << endl;
    warna(NORMAL);
}

// Teks rata kiri di dalam kotak
void barisKiri(string teks) {
    int sisa = LEBAR - 3 - (int)teks.length();
    warna(CYAN);
    cout << "  |";
    warna(NORMAL);
    cout << "   " << teks << string(sisa, ' ');
    warna(CYAN);
    cout << "|" << endl;
    warna(NORMAL);
}

void introduction() {
    system("cls");
    cout << endl;
    garis('=');
    barisTengah("SELAMAT DATANG");
    barisTengah("MINI PROJECT DATA MAHASISWA");
    garis('=');
    barisTengah("");
    barisKiri("Program ini membantu Anda untuk:");
    barisKiri("  > Menambah dan menampilkan data mahasiswa");
    barisKiri("  > Mengurutkan data berdasarkan NIM/Nilai");
    barisKiri("  > Mencari mahasiswa berdasarkan NIM");
    barisTengah("");
    garis('=');
    system("pause");

    system("cls");
    cout << endl;
    garis('=');
    barisTengah("KELOMPOK 2");
    garis('-');
    barisTengah("");
    barisKiri("1. Agus Indra. S            13020260212");
    barisKiri("2. Muhammad Naufal Habibi   13020260210");
    barisTengah("");
    garis('=');
    system("pause");
}

// Menampilkan judul setiap menu
void tampilJudul(string judul) {
    cout << endl;
    garis('=');
    barisTengah(judul);
    garis('=');
}

// Struktur data mahasiswa
struct Mahasiswa {
    string nim;
    string nama;
    double nilai;
};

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
void tambahData(Mahasiswa data[], int &jumlah, int maksData) {
    string nim, nama, nilai;
    bool valid;
    system("cls");
    tampilJudul("TAMBAH DATA MAHASISWA");

    if (jumlah >= maksData) {
        pesan("Data mahasiswa sudah penuh.", MERAH);
        system("pause");
        return;
    }

    // Input NIM, diulang sampai valid
    do {
        valid = true;
        cout << "Masukkan NIM   : ";
        getline(cin, nim);
        if (!nimValid(nim)) {
            pesan("NIM harus 11 digit angka.", MERAH);
            valid = false;
        } else if (nimSudahAda(data, jumlah, nim)) {
            pesan("NIM sudah terdaftar.", MERAH);
            valid = false;
        }
    } while (!valid);

    // Input nama, diulang sampai valid
    do {
        valid = true;
        cout << "Masukkan Nama  : ";
        getline(cin, nama);
        if (nama == "" || nama[0] == ' ') {
            pesan("Nama tidak boleh kosong atau diawali spasi.", MERAH);
            valid = false;
        }
    } while (!valid);

    // Input nilai, diulang sampai valid
    do {
        valid = true;
        cout << "Masukkan Nilai : ";
        getline(cin, nilai);
        if (!nilaiValid(nilai)) {
            pesan("Nilai harus berupa angka 0 - 100.", MERAH);
            valid = false;
        }
    } while (!valid);

    data[jumlah].nim = nim;
    data[jumlah].nama = nama;
    data[jumlah].nilai = stod(nilai);
    jumlah++;

    pesan("\nData mahasiswa berhasil ditambahkan.", HIJAU);
    system("pause");
}

// Menu 2: menampilkan seluruh data mahasiswa
void tampilData(Mahasiswa data[], int jumlah) {
	system("cls");
    tampilJudul("DATA MAHASISWA (NIM | NILAI | NAMA)");

    if (jumlah == 0) {
        pesan("Data mahasiswa masih kosong.", MERAH);
        system("pause");
        return;
    }

    for (int i = 0; i < jumlah; i++) {
        cout << i + 1 << ". " << data[i].nim
             << " | " << data[i].nilai
             << " | " << data[i].nama << endl;
    }
    cout << "Jumlah data: " << jumlah << endl;
    system("pause");
}

// Selection Sort berdasarkan nilai.
// ascending = true: nilai terkecil ke terbesar
// ascending = false: nilai terbesar ke terkecil
int sortNilai(Mahasiswa data[], int jumlah, bool ascending) {
    int perbandingan = 0;

    for (int i = 0; i < jumlah - 1; i++) {
        int indeks = i;

        for (int j = i + 1; j < jumlah; j++) {
            perbandingan++;

            if ((ascending && data[j].nilai < data[indeks].nilai) ||
                (!ascending && data[j].nilai > data[indeks].nilai)) {
                indeks = j;
            }
        }

        Mahasiswa temp = data[i];
        data[i] = data[indeks];
        data[indeks] = temp;
    }

    return perbandingan;
}

// Selection Sort berdasarkan NIM.
// ascending = true: NIM terkecil ke terbesar
// ascending = false: NIM terbesar ke terkecil
int sortNIM(Mahasiswa data[], int jumlah, bool ascending) {
    int perbandingan = 0;

    for (int i = 0; i < jumlah - 1; i++) {
        int indeks = i;

        for (int j = i + 1; j < jumlah; j++) {
            perbandingan++;

            if ((ascending && data[j].nim < data[indeks].nim) ||
                (!ascending && data[j].nim > data[indeks].nim)) {
                indeks = j;
            }
        }

        Mahasiswa temp = data[i];
        data[i] = data[indeks];
        data[indeks] = temp;
    }

    return perbandingan;
}

// Menu 3: memilih kolom dan arah pengurutan
void urutkanData(Mahasiswa data[], int jumlah) {
    system("cls");

    string pilihanKolom, pilihanUrutan;
    int perbandingan;
    bool ascending;

    tampilJudul("URUTKAN DATA MAHASISWA");

    if (jumlah == 0) {
        pesan("Data mahasiswa masih kosong.", MERAH);
        system("pause");
        return;
    }

    cout << "Urutkan berdasarkan:" << endl;
    cout << "1. NIM" << endl;
    cout << "2. Nilai" << endl;
    cout << "Pilih data: ";
    getline(cin, pilihanKolom);

    if (pilihanKolom != "1" && pilihanKolom != "2") {
        pesan("Pilihan data tidak valid.", MERAH);
        system("pause");
        return;
    }
system("cls");
    cout << "\nPilih arah urutan:" << endl;
    cout << "1. Ascending (kecil ke besar)" << endl;
    cout << "2. Descending (besar ke kecil)" << endl;
    cout << "Pilih urutan: ";
    getline(cin, pilihanUrutan);

    if (pilihanUrutan != "1" && pilihanUrutan != "2") {
        pesan("Pilihan urutan tidak valid.", MERAH);
        system("pause");
        return;
    }

    ascending = (pilihanUrutan == "1");

    if (pilihanKolom == "1") {
        perbandingan = sortNIM(data, jumlah, ascending);
    } else {
        perbandingan = sortNilai(data, jumlah, ascending);
    }

    // Hasil urutan ditampilkan di sini (bukan memanggil tampilData),
    // supaya jumlah perbandingan muncul bersama daftar datanya
    system("cls");
    tampilJudul("DATA MAHASISWA (NIM | NILAI | NAMA)");
    for (int i = 0; i < jumlah; i++) {
        cout << i + 1 << ". " << data[i].nim
             << " | " << data[i].nilai
             << " | " << data[i].nama << endl;
    }
    cout << "Jumlah perbandingan: " << perbandingan << endl;
    system("pause");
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
    system("cls");
    string target;
    int posisi, langkah;

    tampilJudul("CARI MAHASISWA BERDASARKAN NIM");

    if (jumlah == 0) {
        pesan("Data mahasiswa masih kosong.", MERAH);
        system("pause");
        return;
    }

    cout << "Masukkan NIM yang dicari : ";
    getline(cin, target);
    if (!nimValid(target)) {
        pesan("NIM harus 11 digit angka.", MERAH);
        system("pause");
        return;
    }

    // Data disalin lalu diurutkan menurut NIM, supaya syarat Binary Search
    // terpenuhi dan urutan data asli tidak berubah
    Mahasiswa *salinan = new Mahasiswa[jumlah];
    for (int i = 0; i < jumlah; i++) {
        salinan[i] = data[i];
    }
    sortNIM(salinan, jumlah, true);

    posisi = binarySearch(salinan, jumlah, target, langkah);

    if (posisi != -1) {
        pesan("\nData ditemukan", HIJAU);
        cout << "NIM   : " << salinan[posisi].nim << endl;
        cout << "Nama  : " << salinan[posisi].nama << endl;
        cout << "Nilai : " << salinan[posisi].nilai << endl;
    } else {
        pesan("\nData mahasiswa tidak ditemukan.", MERAH);
    }
    cout << "Jumlah langkah pencarian: " << langkah << endl;

    delete[] salinan;
    system("pause");
}

// Meminta kapasitas data, diulang sampai berupa angka 1 - 9999
int inputMaksData() {
    string teks;

    while (true) {
        system("cls");
        cout << "Masukkan jumlah maksimal data mahasiswa : ";
        getline(cin, teks);

        bool valid = teks.length() >= 1 && teks.length() <= 4;
        for (int i = 0; i < (int)teks.length(); i++) {
            if (teks[i] < '0' || teks[i] > '9') {
                valid = false;
            }
        }

        if (valid && stoi(teks) > 0) {
            return stoi(teks);
        }

        pesan("Input harus berupa angka 1 - 9999.", MERAH);
        system("pause");
    }
}

// Mengisi data dummy (maksimal 20, atau sebanyak sisa kapasitas)
void isiDataDummy(Mahasiswa data[], int &jumlah, int maksData) {
    const int JUMLAH_DUMMY = 20;

    // NIM sengaja diacak agar hasil pengurutan terlihat
    Mahasiswa dummy[JUMLAH_DUMMY] = {
        {"13020269012", "Andi Pratama",    78.50},
        {"13020269005", "Siti Rahmawati",  91.00},
        {"13020269018", "Budi Santoso",    65.75},
        {"13020269001", "Nur Aisyah",      88.25},
        {"13020269009", "Rizky Ramadhan",  72.00},
        {"13020269020", "Dewi Lestari",    95.50},
        {"13020269003", "Fajar Nugraha",   59.00},
        {"13020269015", "Putri Wulandari", 83.75},
        {"13020269007", "Ahmad Fauzan",    69.50},
        {"13020269011", "Nabila Zahra",    97.00},
        {"13020269016", "Muh. Iqbal",      74.25},
        {"13020269002", "Indah Permata",   86.00},
        {"13020269019", "Arif Hidayat",    55.50},
        {"13020269008", "Rina Marlina",    80.00},
        {"13020269014", "Yusuf Maulana",   92.75},
        {"13020269004", "Fitri Handayani", 67.00},
        {"13020269017", "Reza Saputra",    76.50},
        {"13020269006", "Ayu Anggraini",   89.50},
        {"13020269013", "Ilham Akbar",     62.25},
        {"13020269010", "Wahyu Setiawan",  84.00}
    };

    for (int i = 0; i < JUMLAH_DUMMY && jumlah < maksData; i++) {
        data[jumlah] = dummy[i];
        jumlah++;
    }
}

// Menawarkan pengisian data dummy saat program baru dijalankan
void pilihDataDummy(Mahasiswa data[], int &jumlah, int maksData) {
    string pilihan;

    do {
        system("cls");
        tampilJudul("DATA DUMMY");
        cout << "1. Isi data dummy (maksimal 20 data)" << endl;
        cout << "2. Mulai dengan data kosong" << endl;
        cout << "Pilih : ";
        getline(cin, pilihan);
    } while (pilihan != "1" && pilihan != "2");

    if (pilihan == "1") {
        isiDataDummy(data, jumlah, maksData);
        warna(HIJAU);
        cout << "\n" << jumlah << " data dummy berhasil dimasukkan." << endl;
        warna(NORMAL);
        system("pause");
    }
}

int main() {
    int jumlah = 0;
    string pilihan;

    cout << fixed << setprecision(2);

    introduction();

    int maksData = inputMaksData();
    Mahasiswa *data = new Mahasiswa[maksData];

    pilihDataDummy(data, jumlah, maksData);

    do {
	system("cls");
        tampilJudul("MINI PROJECT DATA MAHASISWA");
        cout << "1. Tambah Data Mahasiswa" << endl;
        cout << "2. Tampilkan Data Mahasiswa" << endl;
        cout << "3. Urutkan Data Mahasiswa" << endl;
        cout << "4. Cari Mahasiswa Berdasarkan NIM" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilih menu : ";
        getline(cin, pilihan);

        if (pilihan == "1") {
            tambahData(data, jumlah, maksData);
        } else if (pilihan == "2") {
            tampilData(data, jumlah);
        } else if (pilihan == "3") {
            urutkanData(data, jumlah);
        } else if (pilihan == "4") {
            cariData(data, jumlah);
        } else if (pilihan == "0") {
            cout << "\nProgram selesai." << endl;
        } else {
            pesan("\nPilihan menu tidak valid.", MERAH);
            system("pause");
        }
    } while (pilihan != "0");
    delete[] data;

    return 0;
}