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

// ================= SEARCHING =================
// Linear Search berdasarkan nama
void cariNama() {
    string kata;
    cout << "Masukkan nama destinasi: ";
    cin.ignore();
    getline(cin, kata);
    kata = keHurufKecil(kata);

    bool ketemu = false;
    for (int i = 0; i < JUMLAH_PAKET; i++) {
        string nama = keHurufKecil(dataPaket[i].nama);
        if (nama.find(kata) != string::npos) {
            if (!ketemu) {
                cout << endl;
                tampilHeader();
            }
            tampilPaket(dataPaket[i]);
            ketemu = true;
        }
    }
    if (!ketemu) {
        cout << "Paket tidak ditemukan." << endl;
    }
}

// Binary Search berdasarkan kisaran harga (data harus urut dulu)
void cariHarga() {
    int hargaMin, hargaMax;
    cout << "Harga minimum: ";
    cin >> hargaMin;
    cout << "Harga maksimum: ";
    cin >> hargaMax;

    Paket salinan[JUMLAH_PAKET];
    for (int i = 0; i < JUMLAH_PAKET; i++) {
        salinan[i] = dataPaket[i];
    }
    bubbleSort(salinan, JUMLAH_PAKET, 2, true);

    // binary search untuk cari posisi pertama yang harganya >= hargaMin
    int kiri = 0, kanan = JUMLAH_PAKET - 1;
    int posisi = JUMLAH_PAKET;
    while (kiri <= kanan) {
        int tengah = (kiri + kanan) / 2;
        if (salinan[tengah].harga >= hargaMin) {
            posisi = tengah;
            kanan = tengah - 1;
        } else {
            kiri = tengah + 1;
        }
    }

    bool ketemu = false;
    for (int i = posisi; i < JUMLAH_PAKET; i++) {
        if (salinan[i].harga > hargaMax) {
            break;
        }
        if (!ketemu) {
            cout << endl;
            tampilHeader();
        }
        tampilPaket(salinan[i]);
        ketemu = true;
    }
    if (!ketemu) {
        cout << "Tidak ada paket pada kisaran harga tersebut." << endl;
    }
}

void menuSearching() {
    int pilih;
    cout << "1. Cari berdasarkan Nama (Linear Search)" << endl;
    cout << "2. Cari berdasarkan Kisaran Harga (Binary Search)" << endl;
    cout << "Pilih: ";
    cin >> pilih;

    if (pilih == 1) {
        cariNama();
    } else if (pilih == 2) {
        cariHarga();
    } else {
        cout << "Pilihan tidak valid!" << endl;
    }
}

// ================= KERANJANG (ARRAY) & RIWAYAT (HASH) =================
const int MAKS_KERANJANG = 20;
int keranjang[MAKS_KERANJANG];   // menyimpan ID paket
int jumlahKeranjang = 0;

struct Booking {
    string idBooking;
    int items[MAKS_KERANJANG];
    int jumlah;
    long long total;
    Booking* next;
};

const int UKURAN_RIWAYAT = 7;
Booking* tabelRiwayat[UKURAN_RIWAYAT];
int nomorBooking = 0;

// fungsi hash untuk string: jumlah kode ASCII mod 7
int hashString(string s) {
    int total = 0;
    for (int i = 0; i < s.length(); i++) {
        total = total + s[i];
    }
    return total % UKURAN_RIWAYAT;
}

void tambahKeKeranjang() {
    int id;
    cout << "Masukkan ID paket: ";
    cin >> id;

    Node* p = cariDiHash(id);
    if (p == NULL) {
        cout << "ID paket tidak ditemukan." << endl;
        return;
    }
    for (int i = 0; i < jumlahKeranjang; i++) {
        if (keranjang[i] == id) {
            cout << "Paket sudah ada di itinerary." << endl;
            return;
        }
    }
    if (jumlahKeranjang == MAKS_KERANJANG) {
        cout << "Keranjang penuh." << endl;
        return;
    }
    keranjang[jumlahKeranjang] = id;
    jumlahKeranjang++;
    cout << p->data.nama << " berhasil ditambahkan." << endl;
}

void hapusDariKeranjang() {
    int id;
    cout << "Masukkan ID paket yang dihapus: ";
    cin >> id;

    int posisi = -1;
    for (int i = 0; i < jumlahKeranjang; i++) {
        if (keranjang[i] == id) {
            posisi = i;
        }
    }
    if (posisi == -1) {
        cout << "Paket tidak ada di itinerary." << endl;
        return;
    }
    // geser elemen setelahnya ke kiri
    for (int i = posisi; i < jumlahKeranjang - 1; i++) {
        keranjang[i] = keranjang[i + 1];
    }
    jumlahKeranjang--;
    cout << "Paket berhasil dihapus." << endl;
}

void lihatKeranjang() {
    if (jumlahKeranjang == 0) {
        cout << "Itinerary masih kosong." << endl;
        return;
    }
    long long total = 0;
    tampilHeader();
    for (int i = 0; i < jumlahKeranjang; i++) {
        Node* p = cariDiHash(keranjang[i]);
        tampilPaket(p->data);
        total = total + p->data.harga;
    }
    cout << "------------------------------------------------------------------" << endl;
    cout << "Total: " << formatRupiah(total) << endl;
}

void checkout() {
    if (jumlahKeranjang == 0) {
        cout << "Itinerary masih kosong." << endl;
        return;
    }

    Booking* baru = new Booking;
    nomorBooking++;
    string angka = to_string(nomorBooking);
    while (angka.length() < 3) {
        angka = "0" + angka;
    }
    baru->idBooking = "BK" + angka;
    baru->jumlah = jumlahKeranjang;
    baru->total = 0;
    for (int i = 0; i < jumlahKeranjang; i++) {
        baru->items[i] = keranjang[i];
        baru->total = baru->total + cariDiHash(keranjang[i])->data.harga;
    }

    // masukkan ke awal chain pada tabel riwayat
    int idx = hashString(baru->idBooking);
    baru->next = tabelRiwayat[idx];
    tabelRiwayat[idx] = baru;

    jumlahKeranjang = 0;   // keranjang dikosongkan
    cout << "Checkout berhasil!" << endl;
    cout << "ID Booking : " << baru->idBooking << endl;
    cout << "Total      : " << formatRupiah(baru->total) << endl;
}

void lihatRiwayat() {
    string id;
    cout << "Masukkan ID Booking (contoh BK001): ";
    cin >> id;

    Booking* bantu = tabelRiwayat[hashString(id)];
    while (bantu != NULL) {
        if (bantu->idBooking == id) {
            cout << endl << "ID Booking: " << bantu->idBooking << endl;
            tampilHeader();
            for (int i = 0; i < bantu->jumlah; i++) {
                tampilPaket(cariDiHash(bantu->items[i])->data);
            }
            cout << "------------------------------------------------------------------" << endl;
            cout << "Total: " << formatRupiah(bantu->total) << endl;
            return;
        }
        bantu = bantu->next;
    }
    cout << "ID Booking tidak ditemukan." << endl;
}

void menuBooking() {
    int pilih;
    do {
        cout << endl << "--- Keranjang Booking & Riwayat ---" << endl;
        cout << "1. Tambah paket ke itinerary" << endl;
        cout << "2. Hapus paket dari itinerary" << endl;
        cout << "3. Lihat itinerary" << endl;
        cout << "4. Checkout" << endl;
        cout << "5. Lihat riwayat berdasarkan ID Booking" << endl;
        cout << "0. Kembali" << endl;
        cout << "Pilih: ";
        cin >> pilih;

        if (pilih == 1) tambahKeKeranjang();
        else if (pilih == 2) hapusDariKeranjang();
        else if (pilih == 3) lihatKeranjang();
        else if (pilih == 4) checkout();
        else if (pilih == 5) lihatRiwayat();
        else if (pilih != 0) cout << "Pilihan tidak valid!" << endl;
    } while (pilih != 0);
}

// ================= GRAF (Matriks Ketetanggaan) =================
const int JUMLAH_TITIK = 10;
const int INF = 999999;
int graf[JUMLAH_TITIK][JUMLAH_TITIK];   // 0 artinya tidak ada jalan

void tambahJalan(int a, int b, int jarak) {
    graf[a][b] = jarak;
    graf[b][a] = jarak;
}

void buatGraf() {
    tambahJalan(0, 1, 5);
    tambahJalan(0, 4, 7);
    tambahJalan(0, 2, 3);
    tambahJalan(1, 3, 4);
    tambahJalan(1, 5, 6);
    tambahJalan(3, 5, 3);
    tambahJalan(3, 7, 8);
    tambahJalan(5, 7, 4);
    tambahJalan(5, 9, 7);
    tambahJalan(7, 9, 2);
    tambahJalan(2, 4, 2);
    tambahJalan(4, 6, 5);
    tambahJalan(4, 8, 6);
    tambahJalan(2, 6, 9);
    tambahJalan(6, 8, 3);
    tambahJalan(8, 9, 5);
}

// ---------- BFS ----------
// tetangga dikunjungi dari yang jaraknya paling dekat
void bfs() {
    bool sudah[JUMLAH_TITIK];
    int level[JUMLAH_TITIK];
    int antrian[JUMLAH_TITIK];
    int depan = 0, belakang = 0;

    for (int i = 0; i < JUMLAH_TITIK; i++) {
        sudah[i] = false;
        level[i] = 0;
    }

    antrian[belakang] = 0;
    belakang++;
    sudah[0] = true;

    cout << "Hasil BFS dari titik 0:" << endl;
    int levelSekarang = -1;

    while (depan < belakang) {
        int u = antrian[depan];
        depan++;

        if (level[u] != levelSekarang) {
            levelSekarang = level[u];
            cout << endl << "Tahap " << levelSekarang << " : ";
        }
        cout << u << " ";

        // kumpulkan tetangga yang belum dikunjungi
        int tetangga[JUMLAH_TITIK];
        int jml = 0;
        for (int v = 0; v < JUMLAH_TITIK; v++) {
            if (graf[u][v] != 0 && !sudah[v]) {
                tetangga[jml] = v;
                jml++;
            }
        }
        // urutkan tetangga berdasarkan jarak (bubble sort)
        for (int i = 0; i < jml - 1; i++) {
            for (int j = 0; j < jml - i - 1; j++) {
                if (graf[u][tetangga[j]] > graf[u][tetangga[j + 1]]) {
                    int temp = tetangga[j];
                    tetangga[j] = tetangga[j + 1];
                    tetangga[j + 1] = temp;
                }
            }
        }
        // masukkan ke antrian
        for (int i = 0; i < jml; i++) {
            sudah[tetangga[i]] = true;
            level[tetangga[i]] = level[u] + 1;
            antrian[belakang] = tetangga[i];
            belakang++;
        }
    }
    cout << endl;
}

// ---------- DFS ----------
bool dikunjungi[JUMLAH_TITIK];

void dfs(int u) {
    dikunjungi[u] = true;
    cout << u << " ";
    for (int v = 0; v < JUMLAH_TITIK; v++) {
        if (graf[u][v] != 0 && !dikunjungi[v]) {
            dfs(v);
        }
    }
}

// ---------- SHORTEST PATH (Dijkstra) ----------
void shortestPath() {
    int tujuan;
    cout << "Masukkan titik tujuan (1-9): ";
    cin >> tujuan;
    if (tujuan < 1 || tujuan > 9) {
        cout << "Titik tidak valid!" << endl;
        return;
    }

    int jarak[JUMLAH_TITIK];
    int sebelum[JUMLAH_TITIK];
    bool selesai[JUMLAH_TITIK];

    for (int i = 0; i < JUMLAH_TITIK; i++) {
        jarak[i] = INF;
        sebelum[i] = -1;
        selesai[i] = false;
    }
    jarak[0] = 0;

    for (int k = 0; k < JUMLAH_TITIK; k++) {
        // cari titik belum selesai dengan jarak terkecil
        int u = -1;
        for (int i = 0; i < JUMLAH_TITIK; i++) {
            if (!selesai[i] && (u == -1 || jarak[i] < jarak[u])) {
                u = i;
            }
        }
        selesai[u] = true;

        for (int v = 0; v < JUMLAH_TITIK; v++) {
            if (graf[u][v] != 0 && jarak[u] + graf[u][v] < jarak[v]) {
                jarak[v] = jarak[u] + graf[u][v];
                sebelum[v] = u;
            }
        }
    }

    // susun rute dari tujuan mundur ke titik 0
    int rute[JUMLAH_TITIK];
    int panjang = 0;
    int now = tujuan;
    while (now != -1) {
        rute[panjang] = now;
        panjang++;
        now = sebelum[now];
    }

    cout << endl << "Rute terpendek : ";
    for (int i = panjang - 1; i >= 0; i--) {
        cout << rute[i];
        if (i != 0) cout << " -> ";
    }
    cout << endl;
    cout << "Jarak total    : " << jarak[tujuan] << " km" << endl;
    cout << "Biaya transport: " << jarak[tujuan] << " km x Rp 3.500 = "
         << formatRupiah((long long)jarak[tujuan] * 3500) << endl;
}

// ---------- MST (Prim) ----------
void mstPrim() {
    int bobot[JUMLAH_TITIK];
    int induk[JUMLAH_TITIK];
    bool masuk[JUMLAH_TITIK];
    int totalJarak = 0;

    for (int i = 0; i < JUMLAH_TITIK; i++) {
        bobot[i] = INF;
        induk[i] = -1;
        masuk[i] = false;
    }
    bobot[0] = 0;

    cout << endl << "Jalur Shuttle Bus (Minimum Spanning Tree - Prim):" << endl;

    for (int k = 0; k < JUMLAH_TITIK; k++) {
        int u = -1;
        for (int i = 0; i < JUMLAH_TITIK; i++) {
            if (!masuk[i] && (u == -1 || bobot[i] < bobot[u])) {
                u = i;
            }
        }
        masuk[u] = true;

        if (induk[u] != -1) {
            cout << "Titik " << induk[u] << " - Titik " << u << " : " << bobot[u] << " km" << endl;
            totalJarak = totalJarak + bobot[u];
        }

        for (int v = 0; v < JUMLAH_TITIK; v++) {
            if (graf[u][v] != 0 && !masuk[v] && graf[u][v] < bobot[v]) {
                bobot[v] = graf[u][v];
                induk[v] = u;
            }
        }
    }
    cout << "Total jarak tempuh minimum: " << totalJarak << " km" << endl;
}

void menuTraversal() {
    cout << endl;
    bfs();
    cout << endl << "Hasil DFS dari titik 0:" << endl;
    for (int i = 0; i < JUMLAH_TITIK; i++) {
        dikunjungi[i] = false;
    }
    dfs(0);
    cout << endl;
}


// ================= MAIN =================
int main() {
    // isi hash table dengan data paket
    for (int i = 0; i < UKURAN_HASH; i++) tabelHash[i] = NULL;
    for (int i = 0; i < UKURAN_RIWAYAT; i++) tabelRiwayat[i] = NULL;
    for (int i = 0; i < JUMLAH_PAKET; i++) {
        masukkanKeHash(dataPaket[i]);
    }

    // isi graf awal dengan 0
    for (int i = 0; i < JUMLAH_TITIK; i++) {
        for (int j = 0; j < JUMLAH_TITIK; j++) {
            graf[i][j] = 0;
        }
    }
    buatGraf();

    int pilihan;
    do {
        cout << endl;
        cout << "=========== NUSANTARA TOUR & TRAVEL ===========" << endl;
        cout << "1. Urutkan Paket Wisata (Sorting)" << endl;
        cout << "2. Cari Paket berdasarkan ID (Hash)" << endl;
        cout << "3. Cari Paket berdasarkan Nama / Harga (Searching)" << endl;
        cout << "4. Keranjang Booking & Riwayat Pemesanan" << endl;
        cout << "5. Rekomendasi Urutan Kunjungan (BFS & DFS)" << endl;
        cout << "6. Rute Terpendek & Biaya Transportasi" << endl;
        cout << "7. Jalur Shuttle Bus (Minimum Spanning Tree)" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilih menu: ";
        cin >> pilihan;

        switch (pilihan) {
        case 1: menuSorting();
        break;
        case 2: menuCarilD();
        break;
        case 3: menuSearching();
        break;
        case 4: menuBooking();
        break;
        case 5: menuTraversal();
        break;
        case 6: shortestPath();
        break;
        case 7: mstPrim(); break;
        case 0: cout << "Terima kasih!" << endl;
        break;
        default: cout << "Menu tidak valid!" << endl;
        }
     } while (pilihan != 0);
 return 0;
}
