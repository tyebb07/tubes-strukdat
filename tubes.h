#ifndef TUBES_H_INCLUDED
#define TUBES_H_INCLUDED

#include <string>
using namespace std;

#define Nil nullptr

typedef struct ElemenPost* AddressPost;
typedef struct ElemenTag* AddressTag;
typedef struct ElemenRelasi* AddressRelasi;
typedef struct NodeBST* BinTree;

struct InfoPost {
    string id;
    string userId;
    string konten;
    string media;
    string waktuBuat;
};

struct InfoTag {
    string id;
    string nama;
};

struct ElemenTag {
    InfoTag info;
    AddressTag next;
    AddressTag prev;
};

struct ElemenRelasi {
    AddressTag tag;
    string waktuTambah;
    AddressRelasi next;
    AddressRelasi prev;
};

struct ListRelasi {
    AddressRelasi first;
    AddressRelasi last;
};

struct ElemenPost {
    InfoPost info;
    ListRelasi relasi;
    AddressPost next;
    AddressPost prev;
};

struct ListPost {
    AddressPost first;
    AddressPost last;
};

struct ListTag {
    AddressTag first;
    AddressTag last;
};

struct NodeBST {
    AddressTag tag;
    BinTree left;
    BinTree right;
};

void createList(ListPost &post, ListTag &tag);
void insertFirstPost(ListPost &list, AddressPost baru);
void insertLastTag(ListTag &list, AddressTag baru);

AddressPost cariPost(ListPost list, string id);
AddressTag cariTag(ListTag list, string id);
bool berelasi(AddressPost post, AddressTag tag);
bool pasangTag(AddressPost post, AddressTag tag,
               AddressRelasi baru, string waktu);

void tampilPost(ListPost list);
void tampilPostTag(ListPost list, AddressTag tag);
void tampilTag(ListTag tags, ListPost posts);

int jumlahTag(AddressPost post);
int jumlahPost(ListPost list, AddressTag tag);
int frekuensi(ListPost list, string idTag, string awal, string akhir);

bool insertBST(BinTree &akar, BinTree baru);
AddressTag cariBST(BinTree akar, string nama);

void inOrder(BinTree akar);
void preOrder(BinTree akar);
void postOrder(BinTree akar);

AddressTag minimum(BinTree akar);
AddressTag maksimum(BinTree akar);
int tinggi(BinTree akar);
int jumlahNode(BinTree akar);

#endif
