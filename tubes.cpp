#include "Tubes.h"
using namespace std;

void createList(ListPost &post, ListTag &tag) {
    post.first = Nil;
    post.last = Nil;
    tag.first = Nil;
    tag.last = Nil;
}

void insertFirstPost(ListPost &list, AddressPost baru) {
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

void insertLastTag(ListTag &list, AddressTag baru) {
    baru->next = Nil;
    baru->prev = list.last;

    if (list.first == Nil) {
        list.first = baru;
    } else {
        list.last->next = baru;
    }
    list.last = baru;
}

AddressPost cariPost(ListPost list, string id) {
    AddressPost p;
    p = list.first;

    while (p != Nil && p->info.id != id) {
        p = p->next;
    }
    return p;
}

AddressTag cariTag(ListTag list, string id) {
    AddressTag p;
    p = list.first;

    while (p != Nil && p->info.id != id) {
        p = p->next;
    }
    return p;
}

bool berelasi(AddressPost post, AddressTag tag) {
    AddressRelasi r;
    r = post->relasi.first;

    while (r != Nil && r->idTag != tag->info.id) {
        r = r->next;
    }
    return r != Nil;
}

void pasangTag(AddressPost post, AddressTag tag, string waktu) {
    AddressRelasi baru, p, sebelum;

    if (!berelasi(post, tag)) {
        baru = new ElemenRelasi;
        baru->idPost = post->info.id;
        baru->idTag = tag->info.id;
        baru->waktuTambah = waktu;
        baru->tag = tag;

        p = post->relasi.first;
        sebelum = Nil;

        while (p != Nil && p->idTag < tag->info.id) {
            sebelum = p;
            p = p->next;
        }

        baru->prev = sebelum;
        baru->next = p;

        if (sebelum == Nil) {
            post->relasi.first = baru;
        } else {
            sebelum->next = baru;
        }

        if (p == Nil) {
            post->relasi.last = baru;
        } else {
            p->prev = baru;
        }
    }
}

void hapusRelasi(AddressPost post, AddressTag tag) {
    AddressRelasi r;
    r = post->relasi.first;

    while (r != Nil && r->idTag != tag->info.id) {
        r = r->next;
    }

    if (r != Nil) {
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
    }
}

void hapusPost(ListPost &list, AddressPost post) {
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

void hapusTag(ListTag &tags, ListPost posts, BinTree &akar, AddressTag tag) {
    AddressPost p;
    p = posts.first;

    while (p != Nil) {
        hapusRelasi(p, tag);
        p = p->next;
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

int jumlahTag(AddressPost post) {
    AddressRelasi r;
    int jumlah;

    jumlah = 0;
    r = post->relasi.first;

    while (r != Nil) {
        jumlah++;
        r = r->next;
    }
    return jumlah;
}

int jumlahPost(ListPost list, AddressTag tag) {
    AddressPost p;
    int jumlah;

    jumlah = 0;
    p = list.first;

    while (p != Nil) {
        if (berelasi(p, tag)) {
            jumlah++;
        }
        p = p->next;
    }
    return jumlah;
}

void tampilPost(ListPost list) {
    AddressPost p;
    AddressRelasi r;

    p = list.first;

    while (p != Nil) {
        cout << "ID Post     : " << p->info.id << endl;
        cout << "ID Pengguna : " << p->info.userId << endl;
        cout << "Konten      : " << p->info.konten << endl;
        cout << "Media       : " << p->info.media << endl;
        cout << "Tanggal     : " << p->info.waktuBuat << endl;
        cout << "Jumlah Tag  : " << jumlahTag(p) << endl;
        cout << "Tag         : ";

        r = p->relasi.first;

        while (r != Nil) {
            cout << "#" << r->tag->info.nama << " ";
            r = r->next;
        }

        cout << endl << endl;
        p = p->next;
    }
}

void tampilPostTag(ListPost list, AddressTag tag) {
    AddressPost p;
    p = list.first;

    while (p != Nil) {
        if (berelasi(p, tag)) {
            cout << p->info.id << " | "
                 << p->info.userId << " | "
                 << p->info.konten << " | "
                 << p->info.media << " | "
                 << p->info.waktuBuat << endl;
        }
        p = p->next;
    }
}

void tampilTag(ListTag tags, ListPost posts) {
    AddressTag t;
    t = tags.first;

    while (t != Nil) {
        cout << "ID Tag      : " << t->info.id << endl;
        cout << "Nama Tag    : #" << t->info.nama << endl;
        cout << "Jumlah Post : " << jumlahPost(posts, t) << endl;

        tampilPostTag(posts, t);

        cout << endl;
        t = t->next;
    }
}

int frekuensi(ListPost list, string idTag, string awal, string akhir) {
    AddressPost p;
    AddressRelasi r;
    int jumlah;

    jumlah = 0;
    p = list.first;

    while (p != Nil) {
        r = p->relasi.first;

        while (r != Nil) {
            if (r->idTag == idTag &&
                r->waktuTambah >= awal &&
                r->waktuTambah <= akhir) {
                jumlah++;
            }
            r = r->next;
        }
        p = p->next;
    }
    return jumlah;
}

void insertBST(BinTree &akar, AddressTag tag) {
    if (akar == Nil) {
        akar = new NodeBST;
        akar->tag = tag;
        akar->left = Nil;
        akar->right = Nil;
    } else if (tag->info.nama < akar->tag->info.nama) {
        insertBST(akar->left, tag);
    } else if (tag->info.nama > akar->tag->info.nama) {
        insertBST(akar->right, tag);
    }
}

AddressTag cariBST(BinTree akar, string nama) {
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

AddressTag minimum(BinTree akar) {
    if (akar == Nil) {
        return Nil;
    }

    while (akar->left != Nil) {
        akar = akar->left;
    }
    return akar->tag;
}

AddressTag maksimum(BinTree akar) {
    if (akar == Nil) {
        return Nil;
    }

    while (akar->right != Nil) {
        akar = akar->right;
    }
    return akar->tag;
}

void hapusBST(BinTree &akar, string nama) {
    BinTree temp;
    AddressTag pengganti;

    if (akar != Nil) {
        if (nama < akar->tag->info.nama) {
            hapusBST(akar->left, nama);
        } else if (nama > akar->tag->info.nama) {
            hapusBST(akar->right, nama);
        } else {
            temp = akar;

            if (akar->left == Nil && akar->right == Nil) {
                akar = Nil;
                delete temp;
            } else if (akar->left == Nil) {
                akar = akar->right;
                delete temp;
            } else if (akar->right == Nil) {
                akar = akar->left;
                delete temp;
            } else {
                pengganti = minimum(akar->right);
                akar->tag = pengganti;
                hapusBST(akar->right, pengganti->info.nama);
            }
        }
    }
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

int tinggi(BinTree akar) {
    int kiri, kanan;

    if (akar == Nil) {
        return 0;
    }

    kiri = tinggi(akar->left);
    kanan = tinggi(akar->right);

    if (kiri > kanan) {
        return kiri + 1;
    } else {
        return kanan + 1;
    }
}

int jumlahNode(BinTree akar) {
    if (akar == Nil) {
        return 0;
    }

    return 1 + jumlahNode(akar->left) + jumlahNode(akar->right);
}

void popularitas(ListTag tags, ListPost posts) {
    struct DataPopularitas {
        string nama;
        int jumlah;
    };

    AddressTag t;
    DataPopularitas temp, *data;
    int n, i, j;

    n = 0;
    t = tags.first;

    while (t != Nil) {
        n++;
        t = t->next;
    }

    if (n == 0) {
        cout << "Belum ada tag." << endl;
        return;
    }

    data = new DataPopularitas[n];
    t = tags.first;

    for (i = 0; i < n; i++) {
        data[i].nama = t->info.nama;
        data[i].jumlah = jumlahPost(posts, t);
        t = t->next;
    }

    for (i = 0; i < n - 1; i++) {
        for (j = 0; j < n - i - 1; j++) {
            if (data[j].jumlah < data[j + 1].jumlah) {
                temp = data[j];
                data[j] = data[j + 1];
                data[j + 1] = temp;
            }
        }
    }

    cout << "=== URUTAN POPULARITAS ===" << endl;

    for (i = 0; i < n; i++) {
        cout << i + 1 << ". #" << data[i].nama
             << " : " << data[i].jumlah << " postingan" << endl;
    }

    cout << endl;
    cout << "Tag paling populer:" << endl;

    if (data[0].jumlah == 0) {
        cout << "Belum ada tag yang digunakan." << endl;
    } else {
        for (i = 0; i < n; i++) {
            if (data[i].jumlah == data[0].jumlah) {
                cout << "#" << data[i].nama << endl;
            }
        }
    }

    delete[] data;
}

void pasanganTag(ListPost posts, ListTag tags) {
    AddressTag t1, t2;
    AddressPost p;
    int jumlah;
    bool ditemukan;

    ditemukan = false;
    t1 = tags.first;

    while (t1 != Nil) {
        t2 = t1->next;

        while (t2 != Nil) {
            jumlah = 0;
            p = posts.first;

            while (p != Nil) {
                if (berelasi(p, t1) && berelasi(p, t2)) {
                    jumlah++;
                }
                p = p->next;
            }

            if (jumlah > 0) {
                cout << "#" << t1->info.nama
                     << " dan #" << t2->info.nama
                     << " : " << jumlah << " kali" << endl;

                ditemukan = true;
            }
            t2 = t2->next;
        }
        t1 = t1->next;
    }

    if (!ditemukan) {
        cout << "Belum ada pasangan tag." << endl;
    }
}

bool tanggalValid(string tanggal) {
    int tahun, bulan, hari, i;
    int batas[13] = {0,31,28,31,30,31,30,31,31,30,31,30,31};
    bool valid;

    valid = tanggal.length() == 10;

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

    if (tahun % 400 == 0 ||
        (tahun % 4 == 0 && tahun % 100 != 0)) {
        batas[2] = 29;
    }

    return tahun > 0 && bulan >= 1 && bulan <= 12 &&
           hari >= 1 && hari <= batas[bulan];
}