#include "Tubes.h"
#include <iostream>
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

    if (list.last == Nil) {
        list.first = baru;
    } else {
        list.last->next = baru;
    }

    list.last = baru;
}

AddressPost cariPost(ListPost list, string id) {
    AddressPost posisi;
    posisi = list.first;

    while (posisi != Nil && posisi->info.id != id) {
        posisi = posisi->next;
    }

    return posisi;
}

AddressTag cariTag(ListTag list, string id) {
    AddressTag posisi;
    posisi = list.first;

    while (posisi != Nil && posisi->info.id != id) {
        posisi = posisi->next;
    }

    return posisi;
}

bool berelasi(AddressPost post, AddressTag tag) {
    AddressRelasi posisi;
    posisi = post->relasi.first;

    while (posisi != Nil && posisi->tag != tag) {
        posisi = posisi->next;
    }

    return posisi != Nil;
}

bool pasangTag(AddressPost post, AddressTag tag,
               AddressRelasi baru, string waktu) {
    if (berelasi(post, tag)) {
        return false;
    }

    baru->tag = tag;
    baru->waktuTambah = waktu;
    baru->prev = Nil;
    baru->next = post->relasi.first;

    if (post->relasi.first == Nil) {
        post->relasi.last = baru;
    } else {
        post->relasi.first->prev = baru;
    }

    post->relasi.first = baru;
    return true;
}

void tampilPost(ListPost list) {
    AddressPost post;
    AddressRelasi relasi;

    post = list.first;

    while (post != Nil) {
        cout << post->info.id << " | " << post->info.userId
             << " | " << post->info.konten;

        relasi = post->relasi.first;
        while (relasi != Nil) {
            cout << " #" << relasi->tag->info.nama;
            relasi = relasi->next;
        }

        cout << endl;
        post = post->next;
    }
}

void tampilPostTag(ListPost list, AddressTag tag) {
    AddressPost post;
    post = list.first;

    while (post != Nil) {
        if (berelasi(post, tag)) {
            cout << post->info.id << " | " << post->info.userId
                 << " | " << post->info.konten << endl;
        }

        post = post->next;
    }
}

void tampilTag(ListTag tags, ListPost posts) {
    AddressTag tag;
    tag = tags.first;

    while (tag != Nil) {
        cout << "#" << tag->info.nama << endl;
        tampilPostTag(posts, tag);
        tag = tag->next;
    }
}

int jumlahTag(AddressPost post) {
    int jumlah;
    AddressRelasi relasi;

    jumlah = 0;
    relasi = post->relasi.first;

    while (relasi != Nil) {
        jumlah++;
        relasi = relasi->next;
    }

    return jumlah;
}

int jumlahPost(ListPost list, AddressTag tag) {
    int jumlah;
    AddressPost post;

    jumlah = 0;
    post = list.first;

    while (post != Nil) {
        if (berelasi(post, tag)) {
            jumlah++;
        }

        post = post->next;
    }

    return jumlah;
}

int frekuensi(ListPost list, string idTag, string awal, string akhir) {
    int jumlah;
    AddressPost post;
    AddressRelasi relasi;

    jumlah = 0;
    post = list.first;

    while (post != Nil) {
        relasi = post->relasi.first;

        while (relasi != Nil) {
            if (relasi->tag->info.id == idTag &&
                relasi->waktuTambah >= awal &&
                relasi->waktuTambah <= akhir) {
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

int tinggi(BinTree akar) {
    int kiri;
    int kanan;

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
