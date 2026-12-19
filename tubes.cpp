#include "tubes.h"
#include <iostream>
using namespace std;

void createList(ListPost &post, ListTag &tag) {
    post.first = Nil;
    post.last = Nil;
    tag.first = Nil;
    tag.last = Nil;
}

void insertFirstPost(ListPost &list, adrPost baru) {
    baru->relasi.first = Nil;
    baru->relasi.last = Nil;
    baru->prev = Nil;
    baru->next = list.first;

    if (list.first == Nil) {
        list.last = baru;
    } else {
        list.first->prev = baru;
    }

    list.first = baru;
}

void insertLastTag(ListTag &list, adrTag baru) {
    baru->next = Nil;
    baru->prev = list.last;

    if (list.last == Nil) {
        list.first = baru;
    } else {
        list.last->next = baru;
    }

    list.last = baru;
}

adrPost cariPost(ListPost list, string id) {
    adrPost posisi = list.first;

    while (posisi != Nil && posisi->info.id != id) {
        posisi = posisi->next;
    }

    return posisi;
}

adrTag cariTag(ListTag list, string id) {
    adrTag posisi = list.first;

    while (posisi != Nil && posisi->info.id != id) {
        posisi = posisi->next;
    }

    return posisi;
}

bool berelasi(adrPost post, adrTag tag) {
    adrRelasi posisi = post->relasi.first;

    while (posisi != Nil && posisi->idTag != tag->info.id) {
        posisi = posisi->next;
    }

    return posisi != Nil;
}

bool pasangTag(adrPost post, adrTag tag, adrRelasi baru, string waktu) {
    if (berelasi(post, tag)) {
        return false;
    }

    adrRelasi posisi = post->relasi.first;
    adrRelasi sebelum = Nil;

    while (posisi != Nil && posisi->idTag < tag->info.id) {
        sebelum = posisi;
        posisi = posisi->next;
    }

    baru->idPost = post->info.id;
    baru->idTag = tag->info.id;
    baru->tag = tag;
    baru->waktuTambah = waktu;
    baru->prev = sebelum;
    baru->next = posisi;

    if (sebelum == Nil) {
        post->relasi.first = baru;
    } else {
        sebelum->next = baru;
    }

    if (posisi == Nil) {
        post->relasi.last = baru;
    } else {
        posisi->prev = baru;
    }

    return true;
}

void tampilPost(ListPost list) {
    adrPost post = list.first;
    adrRelasi relasi;

    while (post != Nil) {
        cout << post->info.id << " | " << post->info.userId << " | "
             << post->info.konten << " | " << post->info.media << " | "
             << post->info.waktuBuat;

        relasi = post->relasi.first;

        while (relasi != Nil) {
            cout << " #" << relasi->tag->info.nama
                 << " (" << relasi->waktuTambah << ")";

            relasi = relasi->next;
        }

        cout << endl;
        post = post->next;
    }
}

void tampilPostTag(ListPost list, adrTag tag) {
    adrPost post = list.first;

    while (post != Nil) {
        if (berelasi(post, tag)) {
            cout << post->info.id << " | " << post->info.userId << " | "
                 << post->info.konten << " | " << post->info.media << " | "
                 << post->info.waktuBuat << endl;
        }

        post = post->next;
    }
}

void tampilTag(ListTag tags, ListPost posts) {
    adrTag tag = tags.first;

    while (tag != Nil) {
        cout << tag->info.id << " #" << tag->info.nama
             << " (" << jumlahPost(posts, tag) << " post)" << endl;

        tampilPostTag(posts, tag);
        tag = tag->next;
    }
}

int jumlahTag(adrPost post) {
    int jumlah = 0;
    adrRelasi relasi = post->relasi.first;

    while (relasi != Nil) {
        jumlah++;
        relasi = relasi->next;
    }

    return jumlah;
}

int jumlahPost(ListPost list, adrTag tag) {
    int jumlah = 0;
    adrPost post = list.first;

    while (post != Nil) {
        if (berelasi(post, tag)) {
            jumlah++;
        }

        post = post->next;
    }

    return jumlah;
}

int frekuensi(ListPost list, string idTag, string awal, string akhir) {
    int jumlah = 0;
    adrPost post = list.first;
    adrRelasi relasi;

    while (post != Nil) {
        relasi = post->relasi.first;

        while (relasi != Nil) {
            if (relasi->idTag == idTag && relasi->waktuTambah >= awal
                && relasi->waktuTambah <= akhir) {
                jumlah++;
            }

            relasi = relasi->next;
        }

        post = post->next;
    }

    return jumlah;
}

bool insertBST(BinTree &akar, BinTree baru) {
    if (akar == Nil) {
        baru->left = Nil;
        baru->right = Nil;
        akar = baru;
        return true;
    }

    if (baru->tag->info.nama < akar->tag->info.nama) {
        return insertBST(akar->left, baru);
    }

    if (baru->tag->info.nama > akar->tag->info.nama) {
        return insertBST(akar->right, baru);
    }

    return false;
}

adrTag cariBST(BinTree akar, string nama) {
    while (akar != Nil && akar->tag->info.nama != nama) {
        if (nama < akar->tag->info.nama) {
            akar = akar->left;
        } else {
            akar = akar->right;
        }
    }

    if (akar == Nil) {
        return Nil;
    }

    return akar->tag;
}

void inOrder(BinTree akar) {
    if (akar != Nil) {
        inOrder(akar->left);
        cout << akar->tag->info.nama << " ";
        inOrder(akar->right);
    }
}

void preOrder(BinTree akar) {
    if (akar != Nil) {
        cout << akar->tag->info.nama << " ";
        preOrder(akar->left);
        preOrder(akar->right);
    }
}

void postOrder(BinTree akar) {
    if (akar != Nil) {
        postOrder(akar->left);
        postOrder(akar->right);
        cout << akar->tag->info.nama << " ";
    }
}

adrTag minimum(BinTree akar) {
    if (akar == Nil) {
        return Nil;
    }

    while (akar->left != Nil) {
        akar = akar->left;
    }

    return akar->tag;
}

adrTag maksimum(BinTree akar) {
    if (akar == Nil) {
        return Nil;
    }

    while (akar->right != Nil) {
        akar = akar->right;
    }

    return akar->tag;
}

int tinggi(BinTree akar) {
    int kiri, kanan;

    if (akar == Nil) {
        return 0;
    }

    kiri = tinggi(akar->left);
    kanan = tinggi(akar->right);

    if (kiri > kanan) {
        return 1 + kiri;
    }

    return 1 + kanan;
}

int jumlahNode(BinTree akar) {
    if (akar == Nil) {
        return 0;
    }

    return 1 + jumlahNode(akar->left) + jumlahNode(akar->right);
}

bool hapusRelasi(adrPost post, adrTag tag) {
    adrRelasi r = post->relasi.first;

    while (r != Nil && r->idTag != tag->info.id) {
        r = r->next;
    }

    if (r == Nil) {
        return false;
    }

    if (r->prev == Nil) {
        post->relasi.first = r->next;
    } else {
        r->prev->next = r->next;
    }

    if (r->next == Nil) {
        post->relasi.last = r->prev;
    } else {
        r->next->prev = r->prev;
    }

    delete r;
    return true;
}

void hapusPost(ListPost &list, adrPost post) {
    while (post->relasi.first != Nil) {
        hapusRelasi(post, post->relasi.first->tag);
    }

    if (post->prev == Nil) {
        list.first = post->next;
    } else {
        post->prev->next = post->next;
    }

    if (post->next == Nil) {
        list.last = post->prev;
    } else {
        post->next->prev = post->prev;
    }

    delete post;
}

void hapusBST(BinTree &akar, string nama) {
    BinTree lama;
    adrTag pengganti;

    if (akar == Nil) {
        return;
    }

    if (nama < akar->tag->info.nama) {
        hapusBST(akar->left, nama);
    } else if (nama > akar->tag->info.nama) {
        hapusBST(akar->right, nama);
    } else if (akar->left != Nil && akar->right != Nil) {
        pengganti = minimum(akar->right);
        akar->tag = pengganti;
        hapusBST(akar->right, pengganti->info.nama);
    } else {
        lama = akar;

        if (akar->left != Nil) {
            akar = akar->left;
        } else {
            akar = akar->right;
        }

        delete lama;
    }
}

void hapusTag(ListTag &tags, ListPost posts, BinTree &akar, adrTag tag) {
    adrPost post = posts.first;

    while (post != Nil) {
        hapusRelasi(post, tag);
        post = post->next;
    }

    hapusBST(akar, tag->info.nama);

    if (tag->prev == Nil) {
        tags.first = tag->next;
    } else {
        tag->prev->next = tag->next;
    }

    if (tag->next == Nil) {
        tags.last = tag->prev;
    } else {
        tag->next->prev = tag->prev;
    }

    delete tag;
}

void popularitas(ListTag tags, ListPost posts, bool hanyaTeratas) {
    struct Peringkat {
        string nama;
        int jumlah;
    };

    int n = 0;
    int i, j;
    adrTag tag = tags.first;

    while (tag != Nil) {
        n++;
        tag = tag->next;
    }

    if (n == 0) {
        cout << "Belum ada tag." << endl;
        return;
    }

    Peringkat *data = new Peringkat[n];

    tag = tags.first;

    for (i = 0; i < n; i++) {
        data[i].nama = tag->info.nama;
        data[i].jumlah = jumlahPost(posts, tag);
        tag = tag->next;
    }

    for (i = 1; i < n; i++) {
        Peringkat simpan = data[i];
        j = i;

        while (j > 0 && data[j - 1].jumlah < simpan.jumlah) {
            data[j] = data[j - 1];
            j--;
        }

        data[j] = simpan;
    }

    if (hanyaTeratas && data[0].jumlah == 0) {
        cout << "Belum ada tag yang dipakai." << endl;
    } else {
        for (i = 0; i < n; i++) {
            if (!hanyaTeratas || data[i].jumlah == data[0].jumlah) {
                cout << "#" << data[i].nama << " : "
                     << data[i].jumlah << " post" << endl;
            }
        }
    }

    delete[] data;
}

bool tanggalValid(string tanggal) {
    int tahun, bulan, hari, i;
    int batas[13] = {0,31,28,31,30,31,30,31,31,30,31,30,31};

    bool valid = tanggal.size() == 10;

    for (i = 0; i < 10 && valid; i++) {
        if (i == 4 || i == 7) {
            valid = tanggal[i] == '-';
        } else {
            valid = tanggal[i] >= '0' && tanggal[i] <= '9';
        }
    }

    if (!valid) {
        return false;
    }

    tahun = stoi(tanggal.substr(0, 4));
    bulan = stoi(tanggal.substr(5, 2));
    hari = stoi(tanggal.substr(8, 2));

    if (tahun % 400 == 0 || (tahun % 4 == 0 && tahun % 100 != 0)) {
        batas[2] = 29;
    }

    return tahun > 0 && bulan >= 1 && bulan <= 12
           && hari >= 1 && hari <= batas[bulan];
}

int hitungPasangan(ListPost posts, adrTag pertama, adrTag kedua) {
    adrPost post = posts.first;
    int jumlah = 0;

    while (post != Nil) {
        if (berelasi(post, pertama) && berelasi(post, kedua)) {
            jumlah++;
        }

        post = post->next;
    }

    return jumlah;
}

void tampilPasangan(ListPost posts, ListTag tags) {
    adrTag pertama, kedua;
    int tertinggi = 0;
    int jumlah, tahap;

    for (tahap = 1; tahap <= 2; tahap++) {
        pertama = tags.first;

        while (pertama != Nil) {
            kedua = pertama->next;

            while (kedua != Nil) {
                jumlah = hitungPasangan(posts, pertama, kedua);

                if (tahap == 1 && jumlah > tertinggi) {
                    tertinggi = jumlah;
                }

                if (tahap == 2 && jumlah == tertinggi && jumlah > 0) {
                    cout << "#" << pertama->info.nama
                         << " + #" << kedua->info.nama
                         << " : " << jumlah << " post" << endl;
                }

                kedua = kedua->next;
            }

            pertama = pertama->next;
        }
    }

    if (tertinggi == 0) {
        cout << "Belum ada pasangan tag.\n";
    }
}