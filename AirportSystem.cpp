// ============================================================
// AirportSystem.cpp - Implementasi logika Sistem ATC Bandara
// Progress 2
// ============================================================
#include "AirportSystem.h"
#include <cctype>
#include <iostream>
#include <limits>

using namespace std;

// Helper Validasi & Format
string toUpperStr(const string& text) {
    string result = text;
    for (size_t i = 0; i < result.size(); i++) {
        result[i] = static_cast<char>(toupper(static_cast<unsigned char>(result[i])));
    }
    return result;
}

int readInt(const string& prompt) {
    int val;
    while (true) {
        cout << prompt;
        if (!(cin >> val)) {
            if (cin.eof()) {
                return 0;
            }
            cout << "[!] Input harus berupa angka. Silakan coba lagi." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        char nextChar = cin.peek();
        if (nextChar != '\n' && nextChar != '\r' && nextChar != ' ' && nextChar != '\t' && nextChar != EOF) {
            cout << "[!] Input tidak valid (hanya boleh angka). Silakan coba lagi." << endl;
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        return val;
    }
}

int readIntInRange(const string& prompt, int minVal, int maxVal) {
    while (true) {
        int val = readInt(prompt);
        if (cin.eof()) {
            return val;
        }
        if (val >= minVal && val <= maxVal) {
            return val;
        }
        cout << "[!] Pilihan harus di antara " << minVal << " sampai " << maxVal << ". Silakan coba lagi." << endl;
    }
}

string findFlightLocation(const string& fn, const PriorityQueue& pq, Runway* headRunway, BSTNode* archiveRoot) {
    string upperFn = toUpperStr(fn);

    QueueNode* qCurr = pq.head;
    while (qCurr != nullptr) {
        if (toUpperStr(qCurr->flightNum) == upperFn) {
            return "Antrean Udara (Queue)";
        }
        qCurr = qCurr->next;
    }

    Runway* rCurr = headRunway;
    while (rCurr != nullptr) {
        if (rCurr->activeFlight != nullptr && toUpperStr(rCurr->activeFlight->flightNum) == upperFn) {
            return rCurr->name;
        }
        rCurr = rCurr->next;
    }

    if (searchBST(archiveRoot, upperFn) != nullptr) {
        return "Arsip Harian (BST)";
    }

    return "";
}

bool isFlightExists(const string& fn, const PriorityQueue& pq, Runway* headRunway, BSTNode* archiveRoot) {
    return !findFlightLocation(fn, pq, headRunway, archiveRoot).empty();
}

// 1. Inisialisasi Data Array Katalog (Dengan beberapa data awal)
AircraftSpec catalog[MAX_CATALOG] = {
    {"ATR72", 1300},
    {"A320",  2100},
    {"B777",  3000}
};
int catalogCount = 3; // Jumlah terisi saat ini

// Menambah tipe baru ke katalog. Ditolak jika array penuh atau tipe sudah ada.
// Return true jika berhasil.
bool addAircraftSpec(const string& type, int minRunway) {
    if (minRunway <= 0) {
        cout << "[ERROR] Panjang landasan minimum harus lebih dari 0 meter!" << endl;
        return false;
    }
    if (catalogCount >= MAX_CATALOG) {
        cout << "[ERROR] Kapasitas Array Katalog Penuh!" << endl;
        return false;
    }
    string upperType = toUpperStr(type);
    // Cek apakah tipe sudah ada
    for (int i = 0; i < catalogCount; i++) {
        if (toUpperStr(catalog[i].type) == upperType) {
            cout << "[INFO] Tipe pesawat " << upperType << " sudah ada di katalog." << endl;
            return false;
        }
    }
    catalog[catalogCount] = {upperType, minRunway};
    catalogCount++;
    return true;
}

// Menampilkan seluruh isi katalog dengan perulangan dari indeks 0
void displayCatalog() {
    cout << "\n=== BUKU KATALOG SPESIFIKASI PESAWAT (ARRAY) ===" << endl;
    for (int i = 0; i < catalogCount; i++) {
        cout << (i + 1) << ". Tipe: " << catalog[i].type 
             << " | Butuh Landasan: " << catalog[i].minRunway << " meter" << endl;
    }
}

// Pencarian linear O(n). Mengembalikan panjang landasan minimum,
// atau -1 jika tipe tidak ada di katalog (dipakai untuk validasi input)
int getRequiredRunway(const string& type) {
    string upperType = toUpperStr(type);
    for (int i = 0; i < catalogCount; i++) {
        if (toUpperStr(catalog[i].type) == upperType) {
            return catalog[i].minRunway;
        }
    }
    return -1;
}

// Mengubah angka prioritas menjadi label yang mudah dibaca
string getPriorityLabel(int priority) {
    switch (priority) {
        case PRIORITY_MAYDAY_KRITIS:
            return "[MAYDAY - KRITIS / FUEL HABIS]";
        case PRIORITY_PAN_PAN_MEDIS:
            return "[PAN-PAN - DARURAT MEDIS]";
        case PRIORITY_NORMAL:
        default:
            return "[NORMAL]";
    }
}

// 2. Implementasi Priority Queue
PriorityQueue::PriorityQueue() {
    head = nullptr;
}

bool PriorityQueue::isEmpty() {
    return head == nullptr;
}

// Menyisipkan pesawat sesuai prioritas. Kompleksitas O(n).
// Tanda '>=' pada while menjaga FIFO: pesawat baru ditaruh di belakang
// pesawat lain yang prioritasnya sama.
void PriorityQueue::enqueue(string fn, string type, int priority) {
    fn = toUpperStr(fn);
    type = toUpperStr(type);
    QueueNode* newNode = new QueueNode{fn, type, priority, nullptr};

    if (head == nullptr || priority > head->priority) {
        newNode->next = head;
        head = newNode;
    } else {
        QueueNode* curr = head;
        while (curr->next != nullptr && curr->next->priority >= priority) {
            curr = curr->next;
        }
        newNode->next = curr->next;
        curr->next = newNode;
    }
}

// Mengeluarkan pesawat terdepan (head). Kompleksitas O(1).
// Pemanggil bertanggung jawab melakukan delete pada node yang dikembalikan.
QueueNode* PriorityQueue::dequeue() {
    if (head == nullptr) return nullptr;
    QueueNode* temp = head;
    head = head->next;
    return temp;
}

void PriorityQueue::display() {
    cout << "\n--- ANTREAN DI UDARA (PRIORITY QUEUE) ---" << endl;
    if (!head) { 
        cout << "[Holding Pattern Kosong / Tidak Ada Pesawat]" << endl; 
        return; 
    }
    QueueNode* curr = head;
    int pos = 1;
    while (curr) {
        cout << pos++ << ". [" << curr->flightNum << " | " << curr->type << "] " 
             << "Level " << curr->priority << " " << getPriorityLabel(curr->priority) << endl;
        curr = curr->next;
    }
}

// 3. Implementasi MLL
int countRunways(Runway* headRunway) {
    int count = 0;
    Runway* curr = headRunway;
    while (curr != nullptr) {
        count++;
        curr = curr->next;
    }
    return count;
}

int countActiveRunways(Runway* headRunway) {
    int count = 0;
    Runway* curr = headRunway;
    while (curr != nullptr) {
        if (curr->activeFlight != nullptr) {
            count++;
        }
        curr = curr->next;
    }
    return count;
}

// Menelusuri semua landasan lewat pointer next, lalu menampilkan statusnya
void displayRunways(Runway* headRunway) {
    cout << "\n--- PETA LANDASAN PACU (MULTI-LINKED LIST) ---" << endl;
    Runway* curr = headRunway;
    int idx = 1;
    while (curr) {
        cout << idx++ << ". " << curr->name << " (" << curr->length << "m) -> Status: ";
        if (curr->activeFlight == nullptr) {
            cout << "[TERSEDIA / KOSONG]" << endl;
        } else {
            cout << "[DIPAKAI] " << curr->activeFlight->flightNum << " (" 
                 << curr->activeFlight->type << ") " 
                 << getPriorityLabel(curr->activeFlight->priority) << endl;
        }
        curr = curr->next;
    }
}

// Mengalokasikan SATU pesawat terdepan ke landasan pertama yang kosong
// dan cukup panjang. Jika tidak ada yang cocok, pesawat tetap di antrean.
void allocateRunway(Runway* headRunway, PriorityQueue& pq) {
    if (pq.isEmpty()) {
        cout << "[INFO] Tidak ada pesawat dalam antrean di udara." << endl;
        return;
    }

    // Cari runway yang kosong dan panjangnya cukup
    Runway* curr = headRunway;
    while (curr != nullptr) {
        if (curr->activeFlight == nullptr) {
            // Intip pesawat terdepan di Queue
            QueueNode* plane = pq.head;
            int req = getRequiredRunway(plane->type);

            if (curr->length >= req) {
                // Keluarkan pesawat dari queue
                plane = pq.dequeue();
                curr->activeFlight = new ChildFlight{plane->flightNum, plane->type, plane->priority};
                cout << "\n>> SUKSES: Pesawat " << plane->flightNum << " " 
                     << getPriorityLabel(plane->priority) << " dialokasikan ke " << curr->name << endl;
                delete plane;
                return;
            }
        }
        curr = curr->next;
    }
    cout << "\n[GAGAL] Tidak ada landasan kosong yang cukup panjang untuk pesawat terdepan saat ini!" << endl;
}

// Menyelesaikan pendaratan pada landasan tertentu (targetRunway >= 1)
// atau semua landasan aktif (targetRunway == -1): data pesawat
// dipindahkan ke arsip BST, child dihapus, dan landasan kosong kembali.
void finishLanding(Runway* headRunway, BSTNode*& archiveRoot, int targetRunway) {
    bool adaPesawat = false;
    Runway* curr = headRunway;
    int idx = 1;

    while (curr != nullptr) {
        if (targetRunway == -1 || idx == targetRunway) {
            if (curr->activeFlight != nullptr) {
                adaPesawat = true;
                ChildFlight* cf = curr->activeFlight;
                archiveRoot = insertBST(archiveRoot, cf->flightNum, cf->type, cf->priority);
                cout << ">> Pesawat " << cf->flightNum << " selesai taxi dari "
                     << curr->name << " -> Berhasil diarsipkan ke BST." << endl;
                delete cf;
                curr->activeFlight = nullptr;
            } else if (idx == targetRunway) {
                cout << "[INFO] " << curr->name << " sedang kosong, tidak ada pesawat yang sedang mendarat." << endl;
                return;
            }
            if (idx == targetRunway) {
                return;
            }
        }
        curr = curr->next;
        idx++;
    }

    if (targetRunway != -1) {
        cout << "[ERROR] Nomor landasan tidak valid." << endl;
    } else if (!adaPesawat) {
        cout << "[INFO] Semua landasan sedang kosong, tidak ada pesawat yang sedang mendarat." << endl;
    }
}

// 4. Implementasi BST
// Menyisipkan data secara rekursif. Nomor penerbangan yang sama tidak disimpan dua kali.
BSTNode* insertBST(BSTNode* root, string fn, string type, int priority) {
    if (root == nullptr) {
        return new BSTNode{fn, type, priority, nullptr, nullptr};
    }
    if (fn < root->flightNum) root->left = insertBST(root->left, fn, type, priority);
    else if (fn > root->flightNum) root->right = insertBST(root->right, fn, type, priority);
    return root;
}

// In-order traversal (kiri, akar, kanan): hasil otomatis terurut menurut nomor penerbangan
void printArsip(BSTNode* root) {
    if (root == nullptr) return;
    printArsip(root->left);
    cout << "  - No: " << root->flightNum << " | Tipe: " << root->type 
         << " | Status: " << getPriorityLabel(root->priority) << endl;
    printArsip(root->right);
}

// Pencarian rekursif. Rata-rata O(log n), terburuk O(n) jika pohon tidak seimbang.
// Mengembalikan nullptr jika data tidak ditemukan.
BSTNode* searchBST(BSTNode* root, string fn) {
    fn = toUpperStr(fn);
    if (root == nullptr || toUpperStr(root->flightNum) == fn) return root;
    if (fn < toUpperStr(root->flightNum)) return searchBST(root->left, fn);
    return searchBST(root->right, fn);
}