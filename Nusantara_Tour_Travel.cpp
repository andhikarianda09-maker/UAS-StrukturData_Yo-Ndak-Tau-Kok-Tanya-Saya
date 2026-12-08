#include <iostream>
#include <string>
using namespace std;

// ================= STRUCT & DATA =================
struct Paket {
    int id;
    string nama;
    string kategori;
    int harga;
};

const int JUMLAH_PAKET = 20;

Paket dataPaket[JUMLAH_PAKET] = {
    {201, "Trekking Air Terjun Sipiso-piso", "Alam", 150000},
    {202, "Camping Bukit Holbung", "Alam", 200000},
    {203, "Snorkeling Pulau Weh", "Alam", 350000},
    {204, "Sunrise Gunung Sibayak", "Alam", 175000},
    {205, "Wisata Danau Toba & Samosir", "Alam", 250000},
    {206, "Tur Kuliner Malam Merdeka Walk", "Kuliner", 120000},
    {207, "Wisata Kopi Tradisional Sidikalang", "Kuliner", 95000},
    {208, "Food Tour Durian & Seafood", "Kuliner", 180000},
    {209, "Kelas Masak Masakan Tradisional", "Kuliner", 220000},
    {210, "Jajanan Pasar Lama Heritage", "Kuliner", 85000},
    {211, "Tur Istana Maimun & Masjid Raya", "Sejarah", 75000},
    {212, "Kunjungan Museum Negeri", "Sejarah", 50000},
    {213, "Wisata Rumah Tjong A Fie", "Sejarah", 65000},
    {214, "Napak Tilas Desa Adat Huta Siallagan", "Sejarah", 110000},
    {215, "Eksplorasi Benteng & Gedung Tua", "Sejarah", 90000},
    {216, "Tiket Terusan Mikie Funland", "Hiburan", 135000},
    {217, "Wahana Air Waterpark", "Hiburan", 100000},
    {218, "Konser Musik & Festival Budaya", "Hiburan", 275000},
    {219, "Taman Hiburan Malam & Bianglala", "Hiburan", 80000},
    {220, "Wahana Outbound & Flying Fox", "Hiburan", 160000}
};

// ================= FUNGSI BANTU =================
// mengubah angka jadi format rupiah, contoh 150000 -> Rp 150.000
string formatRupiah(long long angka) {
    string s = to_string(angka);
    string hasil = "";
    int hitung = 0;
    for (int i = s.length() - 1; i >= 0; i--) {
        hasil = s[i] + hasil;
        hitung++;
        if (hitung % 3 == 0 && i != 0) {
            hasil = "." + hasil;
        }
    }
    return "Rp " + hasil;
}

// mengubah string jadi huruf kecil semua
string keHurufKecil(string s) {
    for (int i = 0; i < s.length(); i++) {
        s[i] = tolower(s[i]);
    }
    return s;
}

// urutan kategori: Alam, Kuliner, Sejarah, Hiburan
int nomorKategori(string k) {
    if (k == "Alam") return 1;
    if (k == "Kuliner") return 2;
    if (k == "Sejarah") return 3;
    return 4;
}

void tampilHeader() {
    cout << "ID    Nama Paket                              Kategori   Harga" << endl;
    cout << "------------------------------------------------------------------" << endl;
}

void tampilPaket(Paket p) {
    cout << p.id << "  " << p.nama;
    // biar rapi, tambah spasi sesuai panjang nama
    for (int i = p.nama.length(); i < 38; i++) cout << " ";
    cout << p.kategori;
    for (int i = p.kategori.length(); i < 11; i++) cout << " ";
    cout << formatRupiah(p.harga) << endl;
}

// ================= HASH TABLE PAKET =================
const int UKURAN_HASH = 11;

struct Node {
    Paket data;
    Node* next;
};

Node* tabelHash[UKURAN_HASH];

int fungsiHash(int id) {
    return id % UKURAN_HASH;
}

void masukkanKeHash(Paket p) {
    int idx = fungsiHash(p.id);
    Node* baru = new Node;
    baru->data = p;
    baru->next = NULL;

    if (tabelHash[idx] == NULL) {
        tabelHash[idx] = baru;
    } else {
        Node* bantu = tabelHash[idx];
        while (bantu->next != NULL) {
            bantu = bantu->next;
        }
        bantu->next = baru;
    }
}

Node* cariDiHash(int id) {
    int idx = fungsiHash(id);
    Node* bantu = tabelHash[idx];
    while (bantu != NULL) {
        if (bantu->data.id == id) {
            return bantu;
        }
        bantu = bantu->next;
    }
    return NULL;
}

void menuCariID() {
    int id;
    cout << "Masukkan ID Paket: ";
    cin >> id;

    Node* hasil = cariDiHash(id);
    if (hasil == NULL) {
        cout << "Paket dengan ID " << id << " tidak ditemukan." << endl;
    } else {
        cout << endl;
        cout << "Bucket   : " << fungsiHash(id) << endl;
        cout << "ID       : " << hasil->data.id << endl;
        cout << "Nama     : " << hasil->data.nama << endl;
        cout << "Kategori : " << hasil->data.kategori << endl;
        cout << "Harga    : " << formatRupiah(hasil->data.harga) << endl;
    }
}

// ================= SORTING (Bubble Sort) =================
// naik = true (termurah), false (termahal)
bool harusTukar(Paket a, Paket b, int mode, bool naik) {
    if (mode == 1) {
        int ka = nomorKategori(a.kategori);
        int kb = nomorKategori(b.kategori);
        if (ka != kb) {
            return ka > kb;
        }
    }
    if (naik) {
        return a.harga > b.harga;
    } else {
        return a.harga < b.harga;
    }
}

void bubbleSort(Paket arr[], int n, int mode, bool naik) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (harusTukar(arr[j], arr[j + 1], mode, naik)) {
                Paket temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

void menuSorting() {
    int mode, urutan;
    cout << "1. Urutkan berdasarkan Kategori lalu Harga" << endl;
    cout << "2. Urutkan berdasarkan Harga saja" << endl;
    cout << "Pilih: ";
    cin >> mode;
    cout << "1. Termurah ke Termahal" << endl;
    cout << "2. Termahal ke Termurah" << endl;
    cout << "Pilih: ";
    cin >> urutan;

    if ((mode != 1 && mode != 2) || (urutan != 1 && urutan != 2)) {
        cout << "Pilihan tidak valid!" << endl;
        return;
    }

    // data asli disalin dulu supaya tidak berubah
    Paket salinan[JUMLAH_PAKET];
    for (int i = 0; i < JUMLAH_PAKET; i++) {
        salinan[i] = dataPaket[i];
    }

    bubbleSort(salinan, JUMLAH_PAKET, mode, urutan == 1);

    cout << endl;
    tampilHeader();
    for (int i = 0; i < JUMLAH_PAKET; i++) {
        tampilPaket(salinan[i]);
    }
}
