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
#define MAX_NILAI_INT ((int)(~0u >> 1))

typedef struct Lagu         *addressLagu;
typedef struct LaguRef      *addressLaguRef;
typedef struct UserFav      *addressUserFav;
typedef struct UserData     *addressUser;
typedef struct BSTNode      *addressBST;
typedef struct GenreNode    *addressGenre;
typedef struct PenyanyiNode *addressPenyanyi;

struct UserData {
    int userId;
    char username[MAX_SHORT];
    char pass[MAX_SHORT];
    char nama[MAX_STR];
    char tipeAkun[MAX_TIPE];
    addressUserFav userFavAdd;
    addressUser nextUser;
    addressUser prevUser;
};

struct UserFav {
    addressLagu laguAdd;
    addressUserFav next;
    addressUserFav prev;
};

struct Lagu {
    int idLagu;
    char judul[MAX_STR];
    char penyanyi[MAX_STR];
    char genre[MAX_STR];
    int durasi;
    int star;
    addressLagu nextLagu;
    addressBST nodeRating;
};

struct BSTNode {
    int idLagu;
    int jumlahDiputar;
    addressLagu lagu;
    addressBST left;
    addressBST right;
};

struct LaguRef {
    addressLagu lagu;
    addressLaguRef next;
};

struct GenreNode {
    char namaGenre[MAX_SHORT];
    addressLaguRef LaguAdd;
    addressGenre next;
};

struct PenyanyiNode {
    char namaPenyanyi[MAX_STR];
    addressLaguRef laguAdd;
    addressPenyanyi next;
};

/* I.S. Katalog boleh kosong dan id berisi ID lagu.
   F.S. Mengembalikan lagu dengan ID tersebut atau NULL. */
addressLagu findLagu(addressLagu head, int id);

/* I.S. Data lagu berupa string berterminator NUL.
   F.S. Mengembalikan lagu lepas yang valid atau NULL jika gagal. */
addressLagu createLagu(int id, const char *judul, const char *penyanyi,
                       const char *genre, int durasi);

/* I.S. Semua head dan root valid. L merupakan lagu lepas milik pemanggil.
   F.S. true jika L masuk ke katalog dan kedua indeks; jika false, data tidak berubah. */
bool addLagu(addressLagu *head, addressBST *root, addressGenre *genres,
             addressPenyanyi *penyanyi, addressLagu L);

/* I.S. Katalog boleh kosong.
   F.S. Mengembalikan jumlah lagu. */
size_t countLagu(addressLagu head);

/* I.S. L valid.
   F.S. Satu baris detail lagu ditampilkan. */
void tampilLagu(addressLagu L);

/* I.S. Katalog boleh kosong.
   F.S. Seluruh lagu tampil sesuai urutan penambahan. */
void tampilLaguAll(addressLagu head);

/* I.S. Semua indeks serta relasi yang mengacu ke lagu sudah dibebaskan.
   F.S. Semua lagu dilepas dan *head menjadi NULL. */
void freeLagu(addressLagu *head);

/* I.S. Daftar genre boleh kosong dan nama valid.
   F.S. Mengembalikan genre yang cocok atau NULL. */
addressGenre findGenre(addressGenre head, const char *nama);

/* I.S. head valid dan nama berupa string berterminator NUL.
   F.S. Mengembalikan genre yang cocok, genre baru di awal, atau NULL jika gagal. */
addressGenre addGenre(addressGenre *head, const char *nama);

/* I.S. Daftar penyanyi boleh kosong dan nama valid.
   F.S. Mengembalikan penyanyi yang cocok atau NULL. */
addressPenyanyi findPenyanyi(addressPenyanyi head, const char *nama);

/* I.S. head valid dan nama berupa string berterminator NUL.
   F.S. Mengembalikan penyanyi yang cocok, penyanyi baru di awal, atau NULL jika gagal. */
addressPenyanyi addPenyanyi(addressPenyanyi *head, const char *nama);

/* I.S. head valid dan L menunjuk ke lagu yang masih hidup.
   F.S. Referensi baru berada di awal daftar jika berhasil. */
bool addLaguRef(addressLaguRef *head, addressLagu L);

/* I.S. Daftar genre boleh kosong.
   F.S. Daftar genre dan jumlah lagu per genre ditampilkan. */
void tampilGenre(addressGenre head);

/* I.S. Daftar penyanyi boleh kosong.
   F.S. Daftar penyanyi dan jumlah lagu per penyanyi ditampilkan. */
void tampilPenyanyi(addressPenyanyi head);

/* I.S. Daftar genre boleh kosong dan nama valid.
   F.S. Lagu milik genre atau pesan pencarian ditampilkan. */
void tampilLaguByGenre(addressGenre head, const char *nama);

/* I.S. Daftar penyanyi boleh kosong dan nama valid.
   F.S. Lagu milik penyanyi atau pesan pencarian ditampilkan. */
void tampilLaguByPenyanyi(addressPenyanyi head, const char *nama);

/* I.S. head menunjuk ke daftar genre.
   F.S. Genre dan referensinya dilepas. Lagu tetap hidup dan *head menjadi NULL. */
void freeGenres(addressGenre *head);

/* I.S. head menunjuk ke daftar penyanyi.
   F.S. Penyanyi dan referensinya dilepas. Lagu tetap hidup dan *head menjadi NULL. */
void freePenyanyi(addressPenyanyi *head);

/* I.S. Daftar pengguna boleh kosong dan username valid.
   F.S. Mengembalikan pengguna dengan username tersebut atau NULL. */
addressUser findUser(addressUser head, const char *username);

/* I.S. Daftar pengguna boleh kosong dan id berisi ID pengguna.
   F.S. Mengembalikan pengguna dengan ID tersebut atau NULL. */
addressUser findUserById(addressUser head, int id);

/* I.S. Semua argumen teks berterminator NUL.
   F.S. Mengembalikan pengguna lepas dengan playlist kosong atau NULL jika gagal. */
addressUser createUser(int id, const char *username, const char *pass,
                       const char *nama, const char *tipe);

/* I.S. head valid dan U merupakan pengguna lepas milik pemanggil.
   F.S. true jika U masuk di akhir daftar. Jika false, daftar tidak berubah. */
bool addUser(addressUser *head, addressUser U);

/* I.S. Daftar pengguna boleh kosong.
   F.S. Mengembalikan jumlah pengguna. */
size_t countUsers(addressUser head);

/* I.S. Daftar pengguna boleh kosong.
   F.S. Menampilkan data pengguna dan jumlahnya tanpa menampilkan kata sandi. */
void tampilUserAll(addressUser head);

/* I.S. head valid dan lagu dalam playlist masih hidup.
   F.S. Pengguna dan relasinya dilepas, star disesuaikan, dan *head menjadi NULL. */
void freeUsers(addressUser *head);

/* I.S. U boleh NULL.
   F.S. Mengembalikan true jika lagu dengan ID tersebut ada di playlist U. */
bool inPlaylist(addressUser U, int id);

/* I.S. U dan L menunjuk ke pengguna dan lagu yang valid.
   F.S. Jika berhasil, relasi masuk di akhir dan star naik satu. */
bool addToFav(addressUser U, addressLagu L);

/* I.S. U boleh NULL dan lagu yang dirujuk relasi masih hidup.
   F.S. Jika ditemukan, relasi pertama yang cocok dilepas dan star turun satu. */
bool removeFromFav(addressUser U, int id);

/* I.S. U boleh NULL.
   F.S. Mengembalikan jumlah relasi pada playlist U. */
size_t countPlaylist(addressUser U);

/* I.S. U boleh NULL dan durasi lagu dinyatakan dalam detik.
   F.S. Mengembalikan total detik playlist atau 0 untuk playlist kosong. */
long long totalDurasiPlaylist(addressUser U);

/* I.S. U boleh NULL.
   F.S. Menampilkan urutan playlist dan total durasi dalam menit serta detik. */
void tampilPlaylistUser(addressUser U);

/* I.S. U valid dan lagu dalam playlist masih hidup.
   F.S. Playlist kosong dan star disesuaikan pada setiap lagu terkait. */
void freePlaylist(addressUser U);

/* I.S. root boleh NULL dan id berisi ID lagu.
   F.S. Mengembalikan node dengan ID tersebut atau NULL. */
addressBST bstSearch(addressBST root, int id);

/* I.S. L valid, nodeRating NULL, dan root boleh NULL.
   F.S. Mengembalikan root. Pada keberhasilan, nodeRating menunjuk ke node baru. */
addressBST bstInsert(addressBST root, addressLagu L);

/* I.S. arr cukup untuk semua node dan *n adalah indeks awal yang valid.
   F.S. Referensi node ditambahkan secara inorder dan *n diperbarui. */
void collectBST(addressBST root, addressBST *arr, size_t *n);

/* I.S. root boleh NULL.
   F.S. Menampilkan isi BST menurut urutan ID. */
void bstInorder(addressBST root);

/* I.S. root valid dan lagu yang dirujuk tiap node masih hidup.
   F.S. Semua node BST dilepas, nodeRating dikosongkan, dan *root menjadi NULL. */
void freeBST(addressBST *root);

/* I.S. root boleh NULL.
   F.S. Menambah counter BST satu kali untuk id yang ditemukan dan menampilkan hasil. */
void playLagu(addressBST root, int id);

/* I.S. Katalog boleh kosong.
   F.S. Menampilkan lagu dengan star terbesar jika ada yang pernah disimpan. */
void tampilPalingBanyakDisimpan(addressLagu head);

/* I.S. Katalog dan daftar genre konsisten; U boleh NULL.
   F.S. Menampilkan lagu yang belum disimpan dari genre lagu favorit U. */
void rekomendasi(addressLagu head, addressGenre genres, addressUser U);

/* I.S. U boleh NULL. seed menentukan urutan acak.
   F.S. Urutan acak ditampilkan dan tautan playlist tetap seperti semula. */
void shufflePlaylist(addressUser U, unsigned int seed);

/* I.S. root dan head menggambarkan katalog yang sama.
   F.S. Menampilkan paling banyak lima lagu menurut jumlah putar. */
void tampilTrending5(addressBST root, addressLagu head);

/* I.S. root dan head menggambarkan katalog yang sama; U boleh NULL.
   F.S. Menampilkan sampai lima lagu populer yang belum disimpan oleh U. */
void tampilPopulerBelumDisimpan(addressBST root, addressLagu head, addressUser U);

/* I.S. A dan B boleh NULL.
   F.S. Menampilkan lagu yang muncul di kedua playlist. */
void tampilLaguSama(addressUser A, addressUser B);

/* I.S. A dan B boleh NULL.
   F.S. Mengembalikan jumlah lagu yang muncul di kedua playlist. */
size_t countIntersection(addressUser A, addressUser B);

/* I.S. U boleh NULL dan kapasitas out minimal MAX_STR.
   F.S. out berisi genre dominan atau string kosong. */
void getGenreDominan(addressUser U, char *out);

/* I.S. U boleh NULL dan kapasitas out minimal MAX_STR.
   F.S. out berisi penyanyi dominan atau string kosong. */
void getPenyanyiDominan(addressUser U, char *out);

/* I.S. top menampung maxN pengguna, nTop valid dan 0 <= maxN <= MAX_USERS.
   F.S. top berisi pengguna lain dengan irisan positif, terurut dari irisan terbesar. */
void getTopUsers(addressUser head, addressUser active, addressUser top[],
                 int *nTop, int maxN);

/* I.S. L valid dan top memuat nTop pengguna.
   F.S. Mengembalikan jumlah pengguna di top yang menyimpan L. */
int countSavedByTop(addressLagu L, addressUser top[], int nTop);

/* I.S. Kepala daftar lagu dan pengguna boleh NULL; U boleh NULL.
   F.S. Menampilkan maksimal sepuluh rekomendasi beserta rincian skor. */
void rekomendasiBerbobot(addressLagu laguHead, addressUser userHead, addressUser U);

#endif
