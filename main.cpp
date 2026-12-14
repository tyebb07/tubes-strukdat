#include "Tubes.h"
#include <iostream>
using namespace std;

int main() {
    ListPost daftarPost;
    ListTag daftarTag;
    BinTree akar;

    const int maksPost = 100;
    const int maksTag = 100;
    const int maksRelasi = 1000;

    ElemenPost dataPost[maksPost];
    ElemenTag dataTag[maksTag];
    NodeBST dataNode[maksTag];
    ElemenRelasi dataRelasi[maksRelasi];

    int banyakPost = 0;
    int banyakTag = 0;
    int banyakRelasi = 0;

    string pilihan;
    string idPost;
    string idTag;
    string namaTag;
    string tanggal;
    string tanggalAwal;
    string tanggalAkhir;

    AddressPost post;
    AddressTag tag;
    bool berhasil;

    createList(daftarPost, daftarTag);
    akar = Nil;

    do {
        cout << endl;
        cout << "=== MENU POSTINGAN DAN TAG ===" << endl;
        cout << "1. Tambah postingan" << endl;
        cout << "2. Tambah tag" << endl;
        cout << "3. Pasang tag pada postingan" << endl;
        cout << "4. Tampilkan semua postingan beserta tag" << endl;
        cout << "5. Tampilkan semua tag beserta postingan" << endl;
        cout << "6. Cari postingan berdasarkan nama tag" << endl;
        cout << "7. Hitung frekuensi tag dalam periode" << endl;
        cout << "8. Tampilkan data BST" << endl;
        cout << "0. Keluar" << endl;
        cout << "Pilih menu: ";
        getline(cin, pilihan);

        if (!cin) {
            pilihan = "0";
        }

        if (pilihan == "1") {
            if (banyakPost == maksPost) {
                cout << "Tempat penyimpanan postingan penuh." << endl;
            } else {
                cout << "ID post: ";
                getline(cin, idPost);

                if (idPost.empty()) {
                    cout << "ID post harus diisi." << endl;
                } else if (cariPost(daftarPost, idPost) != Nil) {
                    cout << "ID post sudah digunakan." << endl;
                } else {
                    post = &dataPost[banyakPost];
                    post->info.id = idPost;

                    cout << "ID pengguna: ";
                    getline(cin, post->info.userId);

                    cout << "Isi postingan: ";
                    getline(cin, post->info.konten);

                    cout << "Media (tekan Enter jika kosong): ";
                    getline(cin, post->info.media);

                    cout << "Tanggal dibuat (YYYY-MM-DD): ";
                    getline(cin, post->info.waktuBuat);

                    insertFirstPost(daftarPost, post);
                    banyakPost++;
                    cout << "Postingan berhasil ditambahkan." << endl;
                }
            }
        } else if (pilihan == "2") {
            if (banyakTag == maksTag) {
                cout << "Tempat penyimpanan tag penuh." << endl;
            } else {
                cout << "ID tag: ";
                getline(cin, idTag);

                cout << "Nama tag (tanpa #): ";
                getline(cin, namaTag);

                if (idTag.empty() || namaTag.empty()) {
                    cout << "ID dan nama tag harus diisi." << endl;
                } else if (cariTag(daftarTag, idTag) != Nil) {
                    cout << "ID tag sudah digunakan." << endl;
                } else if (cariBST(akar, namaTag) != Nil) {
                    cout << "Nama tag sudah digunakan." << endl;
                } else {
                    tag = &dataTag[banyakTag];
                    tag->info.id = idTag;
                    tag->info.nama = namaTag;

                    dataNode[banyakTag].tag = tag;
                    berhasil = insertBST(akar, &dataNode[banyakTag]);

                    if (berhasil) {
                        insertLastTag(daftarTag, tag);
                        banyakTag++;
                        cout << "Tag berhasil ditambahkan." << endl;
                    }
                }
            }
        } else if (pilihan == "3") {
            cout << "ID post yang mau dipasangi tag: ";
            getline(cin, idPost);

            cout << "ID tag yang mau dipasang: ";
            getline(cin, idTag);

            post = cariPost(daftarPost, idPost);
            tag = cariTag(daftarTag, idTag);

            if (post == Nil) {
                cout << "Postingan tidak ditemukan." << endl;
            } else if (tag == Nil) {
                cout << "Tag tidak ditemukan." << endl;
            } else if (berelasi(post, tag)) {
                cout << "Tag tersebut sudah ada pada postingan ini." << endl;
            } else if (banyakRelasi == maksRelasi) {
                cout << "Tempat penyimpanan relasi penuh." << endl;
            } else {
                cout << "Tanggal tag dipasang (YYYY-MM-DD): ";
                getline(cin, tanggal);

                if (tanggal < post->info.waktuBuat) {
                    cout << "Tanggal pemasangan mendahului tanggal post."
                         << endl;
                } else {
                    berhasil = pasangTag(post, tag,
                                         &dataRelasi[banyakRelasi], tanggal);

                    if (berhasil) {
                        banyakRelasi++;
                        cout << "Tag berhasil dipasang." << endl;
                    }
                }
            }
        } else if (pilihan == "4") {
            if (daftarPost.first == Nil) {
                cout << "Belum ada postingan." << endl;
            } else {
                cout << endl << "=== DAFTAR POSTINGAN ===" << endl;
                tampilPost(daftarPost);
            }
        } else if (pilihan == "5") {
            if (daftarTag.first == Nil) {
                cout << "Belum ada tag." << endl;
            } else {
                cout << endl << "=== DAFTAR TAG DAN POSTINGAN ===" << endl;
                tampilTag(daftarTag, daftarPost);
            }
        } else if (pilihan == "6") {
            cout << "Nama tag yang dicari (tanpa #): ";
            getline(cin, namaTag);

            tag = cariBST(akar, namaTag);

            if (tag == Nil) {
                cout << "Tag tidak ditemukan." << endl;
            } else if (jumlahPost(daftarPost, tag) == 0) {
                cout << "Tag tersedia, tetapi belum dipakai." << endl;
            } else {
                cout << "Postingan yang memakai #" << namaTag << ":" << endl;
                tampilPostTag(daftarPost, tag);
            }
        } else if (pilihan == "7") {
            cout << "ID tag yang ingin dihitung: ";
            getline(cin, idTag);

            tag = cariTag(daftarTag, idTag);

            if (tag == Nil) {
                cout << "ID tag tidak ditemukan." << endl;
            } else {
                cout << "Tanggal awal (YYYY-MM-DD): ";
                getline(cin, tanggalAwal);

                cout << "Tanggal akhir (YYYY-MM-DD): ";
                getline(cin, tanggalAkhir);

                if (tanggalAwal > tanggalAkhir) {
                    cout << "Tanggal awal melewati tanggal akhir." << endl;
                } else {
                    cout << "Frekuensi #" << tag->info.nama << ": "
                         << frekuensi(daftarPost, idTag,
                                      tanggalAwal, tanggalAkhir)
                         << " kali" << endl;
                }
            }
        } else if (pilihan == "8") {
            if (akar == Nil) {
                cout << "BST masih kosong. Tambahkan tag dahulu." << endl;
            } else {
                cout << "In-order   : ";
                inOrder(akar);
                cout << endl;

                cout << "Pre-order  : ";
                preOrder(akar);
                cout << endl;

                cout << "Post-order : ";
                postOrder(akar);
                cout << endl;

                cout << "Nama minimum : " << minimum(akar)->info.nama << endl;
                cout << "Nama maksimum: " << maksimum(akar)->info.nama << endl;
                cout << "Tinggi BST   : " << tinggi(akar) << endl;
                cout << "Jumlah simpul: " << jumlahNode(akar) << endl;
            }
        } else if (pilihan == "0") {
            cout << "Program selesai." << endl;
        } else {
            cout << "Pilihan tidak tersedia." << endl;
        }

    } while (pilihan != "0");

    return 0;
}
