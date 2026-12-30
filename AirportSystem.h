// ============================================================
// AirportSystem.h - Deklarasi struktur data Sistem ATC Bandara
// Progress 2
//
// Empat struktur data yang dipakai:
//   1. Array              -> katalog tipe pesawat
//   2. Priority Queue     -> antrean pesawat di udara (linked list)
//   3. Multi-Linked List  -> landasan pacu (parent) dan pesawat aktif (child)
//   4. Binary Search Tree -> arsip pendaratan, diurutkan nomor penerbangan
// ============================================================
#ifndef AIRPORT_SYSTEM_H
#define AIRPORT_SYSTEM_H

#include <string>


// Tingkat prioritas pesawat: makin besar angkanya, makin didahulukan
enum FlightPriority {
    PRIORITY_NORMAL = 1,         // Level 1
    PRIORITY_PAN_PAN_MEDIS = 2,  // Level 2
    PRIORITY_MAYDAY_KRITIS = 3   // Level 3
};


// ---------- 1. ARRAY: katalog tipe pesawat ----------
// Satu elemen katalog: tipe pesawat dan panjang landasan minimumnya (meter)
struct AircraftSpec {
    std::string type;
    int minRunway;
};

const int MAX_CATALOG = 20; // Kapasitas Array
extern AircraftSpec catalog[MAX_CATALOG];
extern int catalogCount;

struct PriorityQueue;
struct Runway;
struct BSTNode;

std::string toUpperStr(const std::string& text);
int readInt(const std::string& prompt);
int readIntInRange(const std::string& prompt, int minVal, int maxVal);
std::string findFlightLocation(const std::string& fn, const PriorityQueue& pq, Runway* headRunway, BSTNode* archiveRoot);
bool isFlightExists(const std::string& fn, const PriorityQueue& pq, Runway* headRunway, BSTNode* archiveRoot);

bool addAircraftSpec(const std::string& type, int minRunway);
void displayCatalog();
int getRequiredRunway(const std::string& type);
std::string getPriorityLabel(int priority);


// ---------- 2. PRIORITY QUEUE: antrean di udara ----------
// Satu node = satu pesawat yang sedang menunggu (holding pattern)
struct QueueNode {
    std::string flightNum;
    std::string type;
    int priority;
    QueueNode* next;
};

// Head selalu pesawat dengan prioritas tertinggi.
// Prioritas sama -> urutan datang (FIFO).
struct PriorityQueue {
    QueueNode* head;

    PriorityQueue();
    void enqueue(std::string fn, std::string type, int priority);
    QueueNode* dequeue();
    void display();
    bool isEmpty();
};


// ---------- 3. MULTI-LINKED LIST: landasan pacu ----------
// Child: pesawat yang sedang memakai sebuah landasan
struct ChildFlight {
    std::string flightNum;
    std::string type;
    int priority;
};

// Parent: satu landasan. 'next' menghubungkan ke landasan berikutnya,
// 'activeFlight' menunjuk pesawat yang aktif (nullptr = landasan kosong)
struct Runway {
    std::string name;
    int length;
    ChildFlight* activeFlight; 
    Runway* next;              
};

int countRunways(Runway* headRunway);
int countActiveRunways(Runway* headRunway);
void displayRunways(Runway* headRunway);
void allocateRunway(Runway* headRunway, PriorityQueue& pq);
void finishLanding(Runway* headRunway, BSTNode*& archiveRoot, int targetRunway = -1);


// ---------- 4. BINARY SEARCH TREE: arsip penerbangan ----------
// Kunci: flightNum. Lebih kecil ke kiri, lebih besar ke kanan
struct BSTNode {
    std::string flightNum;
    std::string type;
    int priority;
    BSTNode* left;
    BSTNode* right;
};

BSTNode* insertBST(BSTNode* root, std::string fn, std::string type, int priority);
void printArsip(BSTNode* root);
BSTNode* searchBST(BSTNode* root, std::string fn);

#endif