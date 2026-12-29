#include "adt.h"
#include "input.h"

/* I.S. Daftar pengguna boleh kosong dan username valid.
   F.S. Mengembalikan pengguna dengan username tersebut atau NULL. */
addressUser findUser(addressUser head, const char *username)
{
    while (head && strcmp(head->username, username) != 0) {
        head = head->nextUser;
    }
    return head;
}

/* I.S. Daftar pengguna boleh kosong dan id berisi ID pengguna.
   F.S. Mengembalikan pengguna dengan ID tersebut atau NULL. */
addressUser findUserById(addressUser head, int id)
{
    while (head && head->userId != id) {
        head = head->nextUser;
    }
    return head;
}

/* I.S. Semua argumen teks berterminator NUL.
   F.S. Mengembalikan pengguna lepas dengan playlist kosong atau NULL jika gagal. */
addressUser createUser(int id, const char *username, const char *pass,
                       const char *nama, const char *tipe)
{
    if (id <= 0 || !teksValid(username, MAX_SHORT) || !teksValid(pass, MAX_SHORT) ||
        !teksValid(nama, MAX_STR) || !teksValid(tipe, MAX_TIPE)) {
        return NULL;
    }

    addressUser U = (addressUser)malloc(sizeof *U);
    if (U) {
        U->userId = id;
        strcpy(U->username, username);
        strcpy(U->pass, pass);
        strcpy(U->nama, nama);
        strcpy(U->tipeAkun, tipe);
        U->userFavAdd = NULL;
        U->nextUser = NULL;
        U->prevUser = NULL;
    }
    return U;
}

/* I.S. head valid dan U merupakan pengguna lepas milik pemanggil.
   F.S. true jika U masuk di akhir daftar. Jika false, daftar tidak berubah. */
bool addUser(addressUser *head, addressUser U)
{
    if (!U || U->nextUser || U->prevUser ||
        findUser(*head, U->username) || findUserById(*head, U->userId)) {
        return false;
    }
    addressUser *tautan = head;
    addressUser sebelumnya = NULL;
    while (*tautan) {
        sebelumnya = *tautan;
        tautan = &sebelumnya->nextUser;
    }
    U->prevUser = sebelumnya;
    *tautan = U;
    return true;
}

/* I.S. Daftar pengguna boleh kosong.
   F.S. Mengembalikan jumlah pengguna. */
size_t countUsers(addressUser head)
{
    size_t jumlah = 0;
    for (addressUser U = head; U; U = U->nextUser) {
        jumlah++;
    }
    return jumlah;
}

/* I.S. Daftar pengguna boleh kosong.
   F.S. Menampilkan data pengguna dan jumlahnya tanpa menampilkan kata sandi. */
void tampilUserAll(addressUser head)
{
    printf("Jumlah pengguna: %zu\n", countUsers(head));
    for (addressUser U = head; U; U = U->nextUser) {
        printf("[%d] %s (%s) | %s\n", U->userId, U->nama, U->username, U->tipeAkun);
    }
}

/* I.S. head valid dan lagu dalam playlist masih hidup.
   F.S. Pengguna dan relasinya dilepas, star disesuaikan, dan *head menjadi NULL. */
void freeUsers(addressUser *head)
{
    while (*head) {
        addressUser U = *head;
        *head = U->nextUser;
        freePlaylist(U);
        free(U);
    }
}
