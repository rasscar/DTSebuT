#ifndef ADT_H
#define ADT_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_STR 100
#define MAX_SHORT 50
#define MAX_TIPE 20
#define MAX_USERS 256

// <<< sec forward
typedef struct Lagu         *addressLagu;
typedef struct LaguRef      *addressLaguRef;
typedef struct UserFav      *addressUserFav;
typedef struct UserData     *addressUser;
typedef struct BSTNode      *addressBST;
typedef struct GenreNode    *addressGenre;
typedef struct PenyanyiNode *addressPenyanyi;

// <<< sec struktur data

// ---------- PARENT : USER DATA (doubly linked) ----------
struct UserData {
    int             userId;
    char            username[MAX_SHORT];
    char            pass[MAX_SHORT];
    char            nama[MAX_STR];
    char            tipeAkun[MAX_TIPE];
    addressUserFav  userFavAdd;
    addressUser     nextUser;
    addressUser     prevUser;
};

// ---------- RELASI : USER FAV (doubly linked, per user) ----------
struct UserFav {
    addressLagu    laguAdd;
    addressUserFav next;
    addressUserFav prev;
};

// ---------- CHILD : LAGU (singly linked) ----------
struct Lagu {
    int         idLagu;
    char        judul[MAX_STR];
    char        penyanyi[MAX_STR];
    char        genre[MAX_STR];
    int         durasi;
    int         star;
    addressLagu nextLagu;
    addressBST  nodeRating;
};

// ---------- BST : KATALOG LAGU (key = idLagu) ----------
struct BSTNode {
    int         idLagu;
    int         jumlahDiputar;
    addressLagu lagu;
    addressBST  left;
    addressBST  right;
};

// ---------- HELPER : LAGU REF (singly linked) ----------
struct LaguRef {
    addressLagu    lagu;
    addressLaguRef next;
};

// ---------- HELPER : GENRE (singly linked) ----------
struct GenreNode {
    char           namaGenre[MAX_SHORT];
    addressLaguRef LaguAdd;
    addressGenre   next;
};

// ---------- HELPER : PENYANYI (singly linked) ----------
struct PenyanyiNode {
    char            namaPenyanyi[MAX_STR];
    addressLaguRef  laguAdd;
    addressPenyanyi next;
};

// <<< sec finder

// cari node Lagu by idLagu
// IS : laguHead terdefinisi (boleh NULL)
// FS : state tetap, hasil = node atau NULL
addressLagu findLagu(addressLagu laguHead, int id);

// cari node User by username
// IS : userHead terdefinisi (boleh NULL)
// FS : state tetap, hasil = node atau NULL
addressUser findUser(addressUser userHead, const char *username);

// cari node Genre by nama
// IS : genreHead terdefinisi (boleh NULL)
// FS : state tetap, hasil = node atau NULL
addressGenre findGenre(addressGenre genreHead, const char *nama);

// cari node Penyanyi by nama
// IS : penyanyiHead terdefinisi (boleh NULL)
// FS : state tetap, hasil = node atau NULL
addressPenyanyi findPenyanyi(addressPenyanyi penyanyiHead, const char *nama);

// cek apakah user U sudah simpan lagu idLagu
// IS : U valid (boleh NULL)
// FS : state tetap, hasil = 1 jika ada, 0 jika tidak
int inPlaylist(addressUser U, int idLagu);

// cari node BST by idLagu
// IS : root terdefinisi (boleh NULL)
// FS : state tetap, hasil = node atau NULL
addressBST bstSearch(addressBST root, int id);

// <<< sec adt lagu / genre / penyanyi (child + helper)

// buat node Lagu baru
// IS : parameter valid
// FS : node Lagu baru, jumlahDiputar=0, star=0, nextLagu=NULL, nodeRating=NULL
addressLagu createLagu(int id, const char *judul, const char *penyanyi,
                       const char *genre, int durasi);

// tambah Lagu ke sistem (list child + BST + Genre + Penyanyi)
// IS : newLagu sudah dialokasi via createLagu
// FS : Lagu ada di 4 struktur; nodeRating menunjuk ke BST node
void addLagu(addressLagu *laguHead, addressBST *katalogRoot,
             addressGenre *genreHead, addressPenyanyi *penyanyiHead,
             addressLagu newLagu);

// insert LaguRef ke head list (insert first, singly)
// IS : *head terdefinisi, L valid
// FS : *head = node baru, next = head lama
void addLaguRef(addressLaguRef *head, addressLagu L);

// tambah genre / ambil existing (insert first)
// IS : *genreHead terdefinisi, nama valid
// FS : node Genre baru di head jika belum ada; LaguAdd=NULL
addressGenre addGenre(addressGenre *genreHead, const char *nama);

// tambah penyanyi / ambil existing (insert first)
// IS : *penyanyiHead terdefinisi, nama valid
// FS : node Penyanyi baru di head jika belum ada; laguAdd=NULL
addressPenyanyi addPenyanyi(addressPenyanyi *penyanyiHead, const char *nama);

// <<< sec adt user (parent)

// buat node User baru (belum ditautkan ke list)
// IS : data user valid
// FS : UserData baru, userFavAdd=NULL, nextUser=prevUser=NULL
addressUser createUser(int id, const char *username, const char *pass,
                       const char *nama, const char *tipe);

// insert user di akhir list (insert last, doubly)
// IS : *userHead terdefinisi (boleh NULL), newUser sudah dialokasi
// FS : UserData baru di akhir list, prev/next tertaut
void addUser(addressUser *userHead, addressUser newUser);

// <<< sec adt user fav (relasi)

// tambah relasi user-lagu (insert last, doubly) + increment star
// IS : U, L valid; L belum ada di playlist U
// FS : UserFav node baru di akhir playlist U; L->star++
void addToFav(addressUser U, addressLagu L);

// hapus relasi user-lagu by idLagu (delete first matching)
// IS : U valid
// FS : jika ada node dengan laguAdd->idLagu cocok, node dihapus
//      dan L->star--; jika tidak ada, state tetap
void removeFromFav(addressUser U, int idLagu);

// <<< sec adt bst

// insert node ke BST katalog (key = idLagu)
// IS : L valid
// FS : BST valid, node baru jumlahDiputar=0, lagu=L
addressBST bstInsert(addressBST root, addressLagu L);

// inorder traversal -> kumpulkan ke array
// IS : arr cukup, *n = 0
// FS : arr[0..*n-1] terisi inorder, *n = jumlah node
void collectBST(addressBST root, addressBST *arr, int *n);

// cetak BST inorder (urut idLagu)
// IS : root terdefinisi (boleh NULL)
// FS : stdout berisi [id] judul - diputar: X per node
void bstInorder(addressBST root);

// <<< sec algo

// putar lagu -> counter++ di BST & Lagu (sinkron)
// IS : root terdefinisi
// FS : jika id ada, jumlahDiputar++ (BST & Lagu); jika tidak, state tetap
void playLagu(addressBST root, int idLagu);

// tampilkan lagu paling banyak disimpan (star tertinggi)
// IS : laguHead terdefinisi (boleh NULL)
// FS : stdout berisi judul + penyanyi + star tertinggi
void tampilPalingBanyakDisimpan(addressLagu laguHead);

// rekomendasi dasar: lagu bergenre sama dgn lagu favorit user
// IS : laguHead, genreHead terdefinisi; U valid
// FS : stdout berisi daftar lagu bergenre sama yang belum disimpan U
void rekomendasi(addressLagu laguHead, addressGenre genreHead, addressUser U);

// total durasi playlist user (detik)
// IS : U valid (boleh NULL -> dianggap kosong)
// FS : state tetap, hasil = total detik (0 jika kosong)
int totalDurasiPlaylist(addressUser U);

// acak urutan tampil playlist (Fisher-Yates)
// IS : U valid
// FS : stdout playlist dalam urutan acak (data tidak berubah)
void shufflePlaylist(addressUser U);

// tampilkan 5 lagu trending (jumlahDiputar terbesar)
// IS : root, laguHead terdefinisi
// FS : stdout berisi 5 lagu dengan jumlahDiputar terbesar
void tampilTrending5(addressBST root, addressLagu laguHead);

// tampilkan lagu yang sama di 2 playlist user
// IS : A, B valid
// FS : stdout berisi daftar lagu irisan playlist A & B
void tampilLaguSama(addressUser A, addressUser B);

// hitung jumlah lagu sama antara playlist 2 user
// IS : A, B valid
// FS : state tetap, hasil = jumlah idLagu yang sama
int countIntersection(addressUser A, addressUser B);

// cari genre dominan pada playlist user
// IS : U valid, out >= 50 byte
// FS : out = nama genre dominan ("" jika playlist kosong)
void getGenreDominan(addressUser U, char *out);

// cari penyanyi dominan pada playlist user
// IS : U valid, out >= MAX_STR byte
// FS : out = nama penyanyi dominan ("" jika playlist kosong)
void getPenyanyiDominan(addressUser U, char *out);

// ambil top-N user paling mirip (irisan tertinggi)
// IS : userHead terdefinisi, active valid, maxN > 0
// FS : top[0..*nTop-1] berisi user mirip terurut irisan desc
void getTopUsers(addressUser userHead, addressUser active,
                 addressUser top[], int *nTop, int maxN);

// hitung berapa user top-N yang simpan lagu L
// IS : L valid, top[] berisi nTop user
// FS : state tetap, hasil = jumlah user top-N yang simpan L
int countSavedByTop(addressLagu L, addressUser top[], int nTop);

// rekomendasi berbobot untuk user U
// skor = 3*genreMatch + 2*penyanyiMatch + (star+5)*(irisanTop10/10)
// syarat: belum disave U, irisanTop10 >= 1
// IS : laguHead, userHead terdefinisi; U valid
// FS : stdout berisi top-10 kandidat terurut skor menurun
void rekomendasiBerbobot(addressLagu laguHead, addressUser userHead,
                         addressUser U);

// <<< sec display

// cetak semua lagu di list child
// IS : laguHead terdefinisi (boleh NULL)
// FS : stdout berisi detail semua lagu
void tampilLaguAll(addressLagu laguHead);

// cetak semua genre + jumlah lagu
// IS : genreHead terdefinisi (boleh NULL)
// FS : stdout berisi daftar genre + count
void tampilGenre(addressGenre genreHead);

// cetak semua penyanyi + jumlah lagu
// IS : penyanyiHead terdefinisi (boleh NULL)
// FS : stdout berisi daftar penyanyi + count
void tampilPenyanyi(addressPenyanyi penyanyiHead);

// cetak lagu bergenre tertentu
// IS : genreHead terdefinisi, namaGenre valid
// FS : stdout berisi lagu bergenre tsb (atau pesan tidak ditemukan)
void tampilLaguByGenre(addressGenre genreHead, const char *namaGenre);

// cetak lagu milik penyanyi tertentu
// IS : penyanyiHead terdefinisi, nama valid
// FS : stdout berisi lagu penyanyi tsb (atau pesan tidak ditemukan)
void tampilLaguByPenyanyi(addressPenyanyi penyanyiHead, const char *nama);

// cetak playlist user + total durasi
// IS : U valid (boleh NULL -> cetak "(kosong)")
// FS : stdout berisi urutan playlist U & total durasi
void tampilPlaylistUser(addressUser U);

#endif // ADT_H
