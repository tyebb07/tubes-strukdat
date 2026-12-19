#include "Tubes.h"
using namespace std;

/* I.S. Program dimulai dengan data kosong.
   F.S. Program selesai dan memori dibersihkan. */

int main() {
    ListPost daftarPost;
    ListTag daftarTag;
    BinTree akar;

    AddressPost post;
    AddressTag tag;

    string pilihan;
    string idPost;
    string idTag;
    string namaTag;
    string tanggal;
    string tanggalAwal;
    string tanggalAkhir;

    createList(daftarPost, daftarTag);
    akar = Nil;

    do {
        cout << endl;
        cout << "========== POSTINGAN DAN TAG ==========" << endl;
        cout << "1. Tambah Postingan" << endl;
        cout << "2. Tambah Tag" << endl;
        cout << "3. Pasang Tag" << endl;
        cout << "4. Hapus Postingan" << endl;
        cout << "5. Hapus Tag" << endl;
        cout << "6. Hapus Relasi" << endl;
        cout << "7. Tampilkan Semua Data" << endl;
        cout << "8. Cari dan Cek Relasi" << endl;
        cout << "9. Frekuensi Tag" << endl;
        cout << "10. Popularitas Tag" << endl;
        cout << "11. Tampilkan BST" << endl;
        cout << "12. Analisis Pasangan Tag" << endl;
        cout << "0. Keluar" << endl;
        cout << "=======================================" << endl;
        cout << "Pilihan: ";
        getline(cin, pilihan);

        if (!cin) {
            pilihan = "0";
        }

        if (pilihan == "1") {
            cout << "ID Post: ";
            getline(cin, idPost);

            if (idPost.empty() ||
                cariPost(daftarPost, idPost) != Nil) {
                cout << "ID tidak valid atau sudah ada." << endl;
            } else {
                post = new ElemenPost;
                post->info.id = idPost;

                cout << "ID Pengguna: ";
                getline(cin, post->info.userId);

                cout << "Konten: ";
                getline(cin, post->info.konten);

                cout << "Media: ";
                getline(cin, post->info.media);

                cout << "Tanggal (YYYY-MM-DD): ";
                getline(cin, post->info.waktuBuat);

                if (tanggalValid(post->info.waktuBuat) &&
                    !post->info.userId.empty() &&
                    (!post->info.konten.empty() ||
                     !post->info.media.empty())) {

                    insertFirstPost(daftarPost, post);
                    cout << "Postingan berhasil ditambahkan." << endl;

                } else {
                    delete post;
                    cout << "Data postingan tidak valid." << endl;
                }
            }

        } else if (pilihan == "2") {
            cout << "ID Tag: ";
            getline(cin, idTag);

            cout << "Nama Tag (tanpa #): ";
            getline(cin, namaTag);

            if (idTag.empty() || namaTag.empty() ||
                namaTag[0] == '#' ||
                cariTag(daftarTag, idTag) != Nil ||
                cariBST(akar, namaTag) != Nil) {

                cout << "Tag tidak valid atau sudah ada." << endl;

            } else {
                tag = new ElemenTag;

                tag->info.id = idTag;
                tag->info.nama = namaTag;

                insertLastTag(daftarTag, tag);
                insertBST(akar, tag);

                cout << "Tag berhasil ditambahkan." << endl;
            }

        } else if (pilihan == "3") {
            cout << "ID Post: ";
            getline(cin, idPost);

            cout << "ID Tag: ";
            getline(cin, idTag);

            post = cariPost(daftarPost, idPost);
            tag = cariTag(daftarTag, idTag);

            if (post == Nil || tag == Nil) {
                cout << "Post atau tag tidak ditemukan." << endl;

            } else if (berelasi(post, tag)) {
                cout << "Tag sudah terpasang." << endl;

            } else {
                cout << "Tanggal pemasangan (YYYY-MM-DD): ";
                getline(cin, tanggal);

                if (tanggalValid(tanggal) &&
                    tanggal >= post->info.waktuBuat) {

                    pasangTag(post, tag, tanggal);
                    cout << "Tag berhasil dipasang." << endl;

                } else {
                    cout << "Tanggal tidak valid." << endl;
                }
            }

        } else if (pilihan == "4") {
            cout << "ID Post: ";
            getline(cin, idPost);

            post = cariPost(daftarPost, idPost);

            if (post != Nil) {
                hapusPost(daftarPost, post);
                cout << "Postingan berhasil dihapus." << endl;
            } else {
                cout << "Postingan tidak ditemukan." << endl;
            }

        } else if (pilihan == "5") {
            cout << "ID Tag: ";
            getline(cin, idTag);

            tag = cariTag(daftarTag, idTag);

            if (tag != Nil) {
                hapusTag(daftarTag, daftarPost, akar, tag);
                cout << "Tag berhasil dihapus." << endl;
            } else {
                cout << "Tag tidak ditemukan." << endl;
            }

        } else if (pilihan == "6") {
            cout << "ID Post: ";
            getline(cin, idPost);

            cout << "ID Tag: ";
            getline(cin, idTag);

            post = cariPost(daftarPost, idPost);
            tag = cariTag(daftarTag, idTag);

            if (post != Nil && tag != Nil &&
                berelasi(post, tag)) {

                hapusRelasi(post, tag);
                cout << "Relasi berhasil dihapus." << endl;

            } else {
                cout << "Relasi tidak ditemukan." << endl;
            }

        } else if (pilihan == "7") {
            cout << endl;
            cout << "=== DAFTAR POSTINGAN ===" << endl;

            if (daftarPost.first == Nil) {
                cout << "Belum ada postingan." << endl;
            } else {
                tampilPost(daftarPost);
            }

            cout << "=== DAFTAR TAG ===" << endl;

            if (daftarTag.first == Nil) {
                cout << "Belum ada tag." << endl;
            } else {
                tampilTag(daftarTag, daftarPost);
            }

        } else if (pilihan == "8") {
            cout << "ID Post (Enter jika hanya mencari tag): ";
            getline(cin, idPost);

            cout << "Nama Tag (Enter jika hanya mencari post): ";
            getline(cin, namaTag);

            post = cariPost(daftarPost, idPost);
            tag = cariBST(akar, namaTag);

            if (!idPost.empty()) {
                if (post != Nil) {
                    cout << "Post ditemukan." << endl;
                    cout << "Konten: " << post->info.konten << endl;
                    cout << "Jumlah tag: "
                         << jumlahTag(post) << endl;
                } else {
                    cout << "Post tidak ditemukan." << endl;
                }
            }

            if (!namaTag.empty()) {
                if (tag != Nil) {
                    cout << "Tag ditemukan." << endl;
                    cout << "ID Tag: " << tag->info.id << endl;
                    cout << "Jumlah post: "
                         << jumlahPost(daftarPost, tag) << endl;

                    tampilPostTag(daftarPost, tag);
                } else {
                    cout << "Tag tidak ditemukan." << endl;
                }
            }

            if (post != Nil && tag != Nil) {
                if (berelasi(post, tag)) {
                    cout << "Post dan tag berelasi." << endl;
                } else {
                    cout << "Post dan tag tidak berelasi." << endl;
                }
            }

            if (idPost.empty() && namaTag.empty()) {
                cout << "Masukkan ID post atau nama tag." << endl;
            }

        } else if (pilihan == "9") {
            cout << "ID Tag: ";
            getline(cin, idTag);

            tag = cariTag(daftarTag, idTag);

            if (tag != Nil) {
                cout << "Tanggal awal (YYYY-MM-DD): ";
                getline(cin, tanggalAwal);

                cout << "Tanggal akhir (YYYY-MM-DD): ";
                getline(cin, tanggalAkhir);

                if (tanggalValid(tanggalAwal) &&
                    tanggalValid(tanggalAkhir) &&
                    tanggalAwal <= tanggalAkhir) {

                    cout << "Frekuensi #" << tag->info.nama << ": "
                         << frekuensi(daftarPost, idTag,
                                      tanggalAwal, tanggalAkhir)
                         << " kali" << endl;

                } else {
                    cout << "Periode tidak valid." << endl;
                }
            } else {
                cout << "Tag tidak ditemukan." << endl;
            }

        } else if (pilihan == "10") {
            popularitas(daftarTag, daftarPost);

        } else if (pilihan == "11") {
            if (akar == Nil) {
                cout << "BST masih kosong." << endl;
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

                cout << "Minimum    : "
                     << minimum(akar)->info.nama << endl;

                cout << "Maksimum   : "
                     << maksimum(akar)->info.nama << endl;

                cout << "Tinggi BST : "
                     << tinggi(akar) << endl;

                cout << "Jumlah Node: "
                     << jumlahNode(akar) << endl;
            }

        } else if (pilihan == "12") {
            pasanganTag(daftarPost, daftarTag);

        } else if (pilihan == "0") {
            cout << "Program selesai." << endl;

        } else {
            cout << "Pilihan tidak tersedia." << endl;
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