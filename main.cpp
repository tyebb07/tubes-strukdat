#include "tubes.h"
#include <iostream>
using namespace std;

/* I.S. Program dimulai dengan data kosong.
   F.S. Pilihan dijalankan dan memori dilepas saat program berakhir. */

int main() {
    ListPost daftarPost;
    ListTag daftarTag;
    BinTree akar = Nil;
    adrPost post;
    adrTag tag;
    adrRelasi relasi;
    BinTree simpul;

    string pilihan, idPost, idTag, namaTag;
    string tanggal, tanggalAwal, tanggalAkhir;

    createList(daftarPost, daftarTag);

        do {
        cout << "\n====================================\n";
        cout << "   POSTINGAN DAN TAG MEDIA SOSIAL\n";
        cout << "====================================\n";
        cout << "1.  Tambah post\n";
        cout << "2.  Tambah tag\n";
        cout << "3.  Pasang tag\n";
        cout << "4.  Semua post dan tag\n";
        cout << "5.  Semua tag dan post\n";
        cout << "6.  Cari post lewat nama tag\n";
        cout << "7.  Frekuensi periode\n";
        cout << "8.  Traversal dan statistik BST\n";
        cout << "9.  Cari post dan hitung tag\n";
        cout << "10. Cari tag dan hitung post\n";
        cout << "11. Cek relasi\n";
        cout << "12. Hapus relasi\n";
        cout << "13. Hapus post\n";
        cout << "14. Hapus tag dan simpul BST\n";
        cout << "15. Tag terpopuler\n";
        cout << "16. Urutan popularitas\n";
        cout << "17. Pasangan tag teratas\n";
        cout << "0.  Keluar\n";
        cout << "====================================\n";

        cout << "Pilih menu: ";
        getline(cin, pilihan);

        if (!cin) {
            pilihan = "0";
        }

        if (pilihan == "1") {
            cout << "ID post: ";
            getline(cin, idPost);

            if (idPost.find_first_not_of(" \t") == string::npos
                || cariPost(daftarPost, idPost) != Nil) {
                cout << "ID post kosong atau sudah ada.\n";
            } else {
                InfoPost info;

                info.id = idPost;

                cout << "ID pengguna: ";
                getline(cin, info.userId);

                cout << "Konten: ";
                getline(cin, info.konten);

                cout << "Media (boleh kosong): ";
                getline(cin, info.media);

                cout << "Tanggal dibuat (YYYY-MM-DD): ";
                getline(cin, info.waktuBuat);

                if (info.userId.find_first_not_of(" \t") == string::npos
                    || (info.konten.empty() && info.media.empty())
                    || !tanggalValid(info.waktuBuat)) {
                    cout << "Periksa pengguna, isi post dan tanggal.\n";
                } else {
                    post = new ElemenPost;
                    post->info = info;

                    insertFirstPost(daftarPost, post);

                    cout << "Post ditambahkan.\n";
                }
            }

        } else if (pilihan == "2") {
            cout << "ID tag: ";
            getline(cin, idTag);

            cout << "Nama tag tanpa #: ";
            getline(cin, namaTag);

            if (idTag.find_first_not_of(" \t") == string::npos
                || namaTag.find_first_not_of(" \t") == string::npos
                || namaTag[0] == '#'
                || cariTag(daftarTag, idTag) != Nil
                || cariBST(akar, namaTag) != Nil) {
                cout << "ID atau nama tag tidak valid atau sudah ada.\n";
            } else {
                tag = new ElemenTag;

                tag->info.id = idTag;
                tag->info.nama = namaTag;

                simpul = new NodeBST;
                simpul->tag = tag;

                insertBST(akar, simpul);
                insertLastTag(daftarTag, tag);

                cout << "Tag ditambahkan.\n";
            }

        } else if (pilihan == "3" || pilihan == "11" || pilihan == "12") {
            cout << "ID post: ";
            getline(cin, idPost);

            post = cariPost(daftarPost, idPost);

            cout << "ID tag: ";
            getline(cin, idTag);

            tag = cariTag(daftarTag, idTag);

            if (post == Nil || tag == Nil) {
                cout << "Post atau tag tidak ditemukan.\n";

            } else if (pilihan == "11") {
                if (berelasi(post, tag)) {
                    cout << "Terhubung.\n";
                } else {
                    cout << "Tidak terhubung.\n";
                }

            } else if (pilihan == "12") {
                if (hapusRelasi(post, tag)) {
                    cout << "Relasi dihapus.\n";
                } else {
                    cout << "Relasi tidak ditemukan.\n";
                }

            } else {
                cout << "Tanggal pemasangan (YYYY-MM-DD): ";
                getline(cin, tanggal);

                if (!tanggalValid(tanggal) || tanggal < post->info.waktuBuat) {
                    cout << "Tanggal tidak valid atau mendahului post.\n";
                } else {
                    relasi = new ElemenRelasi;

                    if (pasangTag(post, tag, relasi, tanggal)) {
                        cout << "Tag terpasang.\n";
                    } else {
                        delete relasi;
                        cout << "Tag sudah terpasang.\n";
                    }
                }
            }

        } else if (pilihan == "4") {
            if (daftarPost.first == Nil) {
                cout << "Belum ada post.\n";
            }

            tampilPost(daftarPost);

        } else if (pilihan == "5") {
            if (daftarTag.first == Nil) {
                cout << "Belum ada tag.\n";
            }

            tampilTag(daftarTag, daftarPost);

        } else if (pilihan == "6") {
            cout << "Nama tag tanpa #: ";
            getline(cin, namaTag);

            tag = cariBST(akar, namaTag);

            if (tag == Nil) {
                cout << "Tag tidak ditemukan.\n";
            } else if (jumlahPost(daftarPost, tag) == 0) {
                cout << "Tag belum dipakai.\n";
            } else {
                tampilPostTag(daftarPost, tag);
            }

        } else if (pilihan == "7") {
            cout << "ID tag: ";
            getline(cin, idTag);

            tag = cariTag(daftarTag, idTag);

            if (tag == Nil) {
                cout << "Tag tidak ditemukan.\n";
            } else {
                cout << "Awal (YYYY-MM-DD): ";
                getline(cin, tanggalAwal);

                cout << "Akhir (YYYY-MM-DD): ";
                getline(cin, tanggalAkhir);

                if (tanggalValid(tanggalAwal)
                    && tanggalValid(tanggalAkhir)
                    && tanggalAwal <= tanggalAkhir) {

                    cout << "Frekuensi: "
                         << frekuensi(daftarPost, tag->info.id,
                                      tanggalAwal, tanggalAkhir)
                         << endl;

                } else {
                    cout << "Periode tidak valid.\n";
                }
            }

        } else if (pilihan == "8") {
            if (akar == Nil) {
                cout << "BST kosong. Tinggi: 0, jumlah: 0\n";
            } else {
                cout << "In-order: ";
                inOrder(akar);

                cout << "\nPre-order: ";
                preOrder(akar);

                cout << "\nPost-order: ";
                postOrder(akar);

                cout << "\nMinimum: " << minimum(akar)->info.nama << endl;
                cout << "Maksimum: " << maksimum(akar)->info.nama << endl;
                cout << "Tinggi: " << tinggi(akar) << endl;
                cout << "Jumlah simpul: " << jumlahNode(akar) << endl;
            }

        } else if (pilihan == "9" || pilihan == "13") {
            cout << "ID post: ";
            getline(cin, idPost);

            post = cariPost(daftarPost, idPost);

            if (post == Nil) {
                cout << "Post tidak ditemukan.\n";

            } else if (pilihan == "9") {
                cout << post->info.id << " | "
                     << post->info.userId << " | "
                     << post->info.konten << " | "
                     << post->info.media << " | "
                     << post->info.waktuBuat << endl;

                cout << "Jumlah tag: " << jumlahTag(post) << endl;

            } else {
                hapusPost(daftarPost, post);
                cout << "Post dihapus.\n";
            }

        } else if (pilihan == "10" || pilihan == "14") {
            cout << "ID tag: ";
            getline(cin, idTag);

            tag = cariTag(daftarTag, idTag);

            if (tag == Nil) {
                cout << "Tag tidak ditemukan.\n";

            } else if (pilihan == "10") {
                cout << "#" << tag->info.nama
                     << " | Jumlah post: "
                     << jumlahPost(daftarPost, tag) << endl;

            } else {
                hapusTag(daftarTag, daftarPost, akar, tag);
                cout << "Tag dihapus.\n";
            }

        } else if (pilihan == "15" || pilihan == "16") {
            popularitas(daftarTag, daftarPost, pilihan == "15");

        } else if (pilihan == "17") {
            tampilPasangan(daftarPost, daftarTag);

        } else if (pilihan != "0") {
            cout << "Pilihan tidak tersedia.\n";
        }

    } while (pilihan != "0" && cin);

    while (daftarPost.first != Nil) {
        hapusPost(daftarPost, daftarPost.first);
    }

    while (daftarTag.first != Nil) {
        hapusTag(daftarTag, daftarPost, akar, daftarTag.first);
    }

    return 0;
}