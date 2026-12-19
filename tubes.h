#ifndef TUBES_H_INCLUDED
#define TUBES_H_INCLUDED

#include <iostream>
#include <string>
using namespace std;

#define Nil nullptr

typedef struct ElemenPost* AddressPost;
typedef struct ElemenTag* AddressTag;
typedef struct ElemenRelasi* AddressRelasi;
typedef struct NodeBST* BinTree;

struct InfoPost {
    string id, userId, konten, media, waktuBuat;
};

struct InfoTag {
    string id, nama;
};

struct ElemenTag {
    InfoTag info;
    AddressTag next, prev;
};

struct ElemenRelasi {
    string idPost, idTag, waktuTambah;
    AddressTag tag;
    AddressRelasi next, prev;
};

struct ListRelasi {
    AddressRelasi first, last;
};

struct ElemenPost {
    InfoPost info;
    ListRelasi relasi;
    AddressPost next, prev;
};

struct ListPost {
    AddressPost first, last;
};

struct ListTag {
    AddressTag first, last;
};

struct NodeBST {
    AddressTag tag;
    BinTree left, right;
};

/* I.S. List baru dibuat.
   F.S. Kedua list kosong. */
void createList(ListPost &post, ListTag &tag);

/* I.S. Post baru tersedia.
   F.S. Post masuk di awal list. */
void insertFirstPost(ListPost &list, AddressPost baru);

/* I.S. Tag baru tersedia.
   F.S. Tag masuk di akhir list. */
void insertLastTag(ListTag &list, AddressTag baru);

/* I.S. List post tersedia.
   F.S. Menghasilkan alamat post atau Nil. */
AddressPost cariPost(ListPost list, string id);

/* I.S. List tag tersedia.
   F.S. Menghasilkan alamat tag atau Nil. */
AddressTag cariTag(ListTag list, string id);

/* I.S. Post dan tag valid.
   F.S. Menghasilkan status relasi. */
bool berelasi(AddressPost post, AddressTag tag);

/* I.S. Post dan tag tersedia.
   F.S. Relasi ditambahkan jika belum ada. */
void pasangTag(AddressPost post, AddressTag tag, string waktu);

/* I.S. Post dan tag valid.
   F.S. Relasi dihapus jika ditemukan. */
void hapusRelasi(AddressPost post, AddressTag tag);

/* I.S. Post terdaftar.
   F.S. Post beserta relasinya dihapus. */
void hapusPost(ListPost &list, AddressPost post);

/* I.S. Tag terdaftar.
   F.S. Tag beserta relasi dan simpul BST dihapus. */
void hapusTag(ListTag &tags, ListPost posts, BinTree &akar, AddressTag tag);

/* I.S. List post tersedia.
   F.S. Semua postingan dan tag ditampilkan. */
void tampilPost(ListPost list);

/* I.S. Tag valid.
   F.S. Postingan pengguna tag ditampilkan. */
void tampilPostTag(ListPost list, AddressTag tag);

/* I.S. Kedua list tersedia.
   F.S. Semua tag dan postingan ditampilkan. */
void tampilTag(ListTag tags, ListPost posts);

/* I.S. Post valid.
   F.S. Menghasilkan jumlah tag. */
int jumlahTag(AddressPost post);

/* I.S. Tag valid.
   F.S. Menghasilkan jumlah postingan. */
int jumlahPost(ListPost list, AddressTag tag);

/* I.S. Rentang tanggal valid.
   F.S. Menghasilkan frekuensi tag. */
int frekuensi(ListPost list, string idTag, string awal, string akhir);

/* I.S. Kedua list tersedia.
   F.S. Popularitas tag ditampilkan secara menurun. */
void popularitas(ListTag tags, ListPost posts);

/* I.S. Kedua list tersedia.
   F.S. Pasangan tag dan frekuensinya ditampilkan. */
void pasanganTag(ListPost posts, ListTag tags);

/* I.S. Tag valid dan nama belum terdaftar.
   F.S. Simpul ditambahkan ke BST. */
void insertBST(BinTree &akar, AddressTag tag);

/* I.S. BST tersedia.
   F.S. Menghasilkan alamat tag atau Nil. */
AddressTag cariBST(BinTree akar, string nama);

/* I.S. BST tersedia.
   F.S. Simpul dihapus jika ditemukan. */
void hapusBST(BinTree &akar, string nama);

/* I.S. BST tersedia.
   F.S. Traversal inorder ditampilkan. */
void inOrder(BinTree akar);

/* I.S. BST tersedia.
   F.S. Traversal preorder ditampilkan. */
void preOrder(BinTree akar);

/* I.S. BST tersedia.
   F.S. Traversal postorder ditampilkan. */
void postOrder(BinTree akar);

/* I.S. BST tersedia.
   F.S. Menghasilkan tag minimum atau Nil. */
AddressTag minimum(BinTree akar);

/* I.S. BST tersedia.
   F.S. Menghasilkan tag maksimum atau Nil. */
AddressTag maksimum(BinTree akar);

/* I.S. BST tersedia.
   F.S. Menghasilkan tinggi BST. */
int tinggi(BinTree akar);

/* I.S. BST tersedia.
   F.S. Menghasilkan jumlah simpul BST. */
int jumlahNode(BinTree akar);

/* I.S. Tanggal berupa string.
   F.S. Menghasilkan status validitas tanggal. */
bool tanggalValid(string tanggal);

#endif