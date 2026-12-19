#ifndef TUBES_H_INCLUDED
#define TUBES_H_INCLUDED

#include <string>
using namespace std;

#define Nil nullptr

typedef struct ElemenPost* adrPost;
typedef struct ElemenTag* adrTag;
typedef struct ElemenRelasi* adrRelasi;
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
    adrTag next;
    adrTag prev;
};

struct ElemenRelasi {
    string idPost;
    string idTag;
    adrTag tag;
    string waktuTambah;
    adrRelasi next;
    adrRelasi prev;
};

struct ListRelasi {
    adrRelasi first;
    adrRelasi last;
};

struct ElemenPost {
    InfoPost info;
    ListRelasi relasi;
    adrPost next;
    adrPost prev;
};

struct ListPost {
    adrPost first;
    adrPost last;
};

struct ListTag {
    adrTag first;
    adrTag last;
};

struct NodeBST {
    adrTag tag;
    BinTree left;
    BinTree right;
};

/* I.S. Kedua list baru dibuat.
   F.S. Kepala dan ekor kedua list kosong. */
void createList(ListPost &post, ListTag &tag);

/* I.S. Post baru memiliki ID unik dan belum terhubung.
   F.S. Post menjadi kepala dengan list relasi kosong. */
void insertFirstPost(ListPost &list, adrPost baru);

/* I.S. Tag baru memiliki ID dan nama unik.
   F.S. Tag menjadi ekor list. */
void insertLastTag(ListTag &list, adrTag baru);

/* I.S. List boleh kosong.
   F.S. Menghasilkan alamat post dengan ID yang dicari, atau Nil. */
adrPost cariPost(ListPost list, string id);

/* I.S. List boleh kosong.
   F.S. Menghasilkan alamat tag dengan ID yang dicari, atau Nil. */
adrTag cariTag(ListTag list, string id);

/* I.S. Kedua alamat valid.
   F.S. Menghasilkan true jika tag terpasang pada post. */
bool berelasi(adrPost post, adrTag tag);

/* I.S. Post dan tag terdaftar, simpul baru belum dipakai.
   F.S. Menyisipkan relasi menurut ID tag dan menghasilkan true,
        atau false untuk duplikat. */
bool pasangTag(adrPost post, adrTag tag, adrRelasi baru, string waktu);

/* I.S. List boleh kosong.
   F.S. Mencetak setiap post beserta nama tag miliknya. */
void tampilPost(ListPost list);

/* I.S. Tag valid.
   F.S. Mencetak ID, pengguna dan isi setiap post yang memakai tag. */
void tampilPostTag(ListPost list, adrTag tag);

/* I.S. Kedua list tersedia.
   F.S. Mencetak semua tag beserta post pemakainya. */
void tampilTag(ListTag tags, ListPost posts);

/* I.S. Post valid.
   F.S. Menghitung banyak relasi pada satu post. */
int jumlahTag(adrPost post);

/* I.S. Tag valid.
   F.S. Menghitung post yang menggunakan tag. */
int jumlahPost(ListPost list, adrTag tag);

/* I.S. Tanggal valid berformat YYYY-MM-DD, awal tidak melewati akhir.
   F.S. Menghitung pemakaian ID tag pada periode termasuk kedua batas. */
int frekuensi(ListPost list, string idTag, string awal, string akhir);

/* I.S. Akar valid atau Nil, simpul baru menunjuk tag valid.
   F.S. Menyisipkan berdasarkan nama. Nama duplikat menghasilkan false. */
bool insertBST(BinTree &akar, BinTree baru);

/* I.S. BST valid atau kosong.
   F.S. Menghasilkan alamat tag berdasarkan nama, atau Nil. */
adrTag cariBST(BinTree akar, string nama);

/* I.S. BST boleh kosong.
   F.S. Mencetak nama tag dalam urutan kiri akar kanan. */
void inOrder(BinTree akar);

/* I.S. BST boleh kosong.
   F.S. Mencetak nama tag dalam urutan akar kiri kanan. */
void preOrder(BinTree akar);

/* I.S. BST boleh kosong.
   F.S. Mencetak nama tag dalam urutan kiri kanan akar. */
void postOrder(BinTree akar);

/* I.S. BST boleh kosong.
   F.S. Menghasilkan tag dengan nama minimum secara alfabetis, atau Nil. */
adrTag minimum(BinTree akar);

/* I.S. BST boleh kosong.
   F.S. Menghasilkan tag dengan nama maksimum secara alfabetis, atau Nil. */
adrTag maksimum(BinTree akar);

/* I.S. BST boleh kosong.
   F.S. Menghitung tinggi dalam tingkat. Pohon kosong bernilai nol. */
int tinggi(BinTree akar);

/* I.S. BST boleh kosong.
   F.S. Menjumlahkan akar dan simpul kedua subpohon. */
int jumlahNode(BinTree akar);

/* I.S. Post dan tag valid, relasi dialokasikan dengan new.
   F.S. Menghapus pasangan yang ditemukan dan mengembalikan true,
        atau false bila tidak ada. */
bool hapusRelasi(adrPost post, adrTag tag);

/* I.S. Post terdaftar dan dialokasikan dengan new.
   F.S. Menghapus post beserta relasinya. Tag tetap terdaftar. */
void hapusPost(ListPost &list, adrPost post);

/* I.S. BST berisi simpul dinamis atau kosong.
   F.S. Menghapus simpul bernama sesuai kunci bila ditemukan. */
void hapusBST(BinTree &akar, string nama);

/* I.S. Tag dinamis terdaftar pada list dan BST.
   F.S. Menghapus seluruh relasi menuju tag, simpul BST, lalu tag. */
void hapusTag(ListTag &tags, ListPost posts, BinTree &akar, adrTag tag);

/* I.S. Kedua list tersedia.
   F.S. Menampilkan semua tag teratas yang dipakai
        atau seluruh peringkat menurun. */
void popularitas(ListTag tags, ListPost posts, bool hanyaTeratas);

/* I.S. Masukan berupa teks.
   F.S. Memeriksa format YYYY-MM-DD, bulan, hari dan tahun kabisat. */
bool tanggalValid(string tanggal);

/* I.S. Dua tag berbeda dan valid.
   F.S. Menghasilkan jumlah post yang memakai keduanya. */
int hitungPasangan(ListPost posts, adrTag pertama, adrTag kedua);

/* I.S. List tersedia, boleh kosong.
   F.S. Semua pasangan dengan frekuensi bersama tertinggi ditampilkan. */
void tampilPasangan(ListPost posts, ListTag tags);

#endif