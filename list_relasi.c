#include "adt.h"

/* I.S. U boleh NULL.
   F.S. Mengembalikan true jika lagu dengan ID tersebut ada di playlist U. */
bool inPlaylist(addressUser U, int id)
{
    addressUserFav F = U ? U->userFavAdd : NULL;
    while (F && F->laguAdd->idLagu != id) {
        F = F->next;
    }
    return F != NULL;
}

/* I.S. U dan L menunjuk ke pengguna dan lagu yang valid.
   F.S. Jika berhasil, relasi masuk di akhir dan star naik satu. */
bool addToFav(addressUser U, addressLagu L)
{
    if (!U || !L || L->star == MAX_NILAI_INT || inPlaylist(U, L->idLagu)) {
        return false;
    }

    addressUserFav F = (addressUserFav)malloc(sizeof *F);
    if (!F) {
        return false;
    }

    addressUserFav *tautan = &U->userFavAdd;
    addressUserFav sebelumnya = NULL;
    while (*tautan) {
        sebelumnya = *tautan;
        tautan = &sebelumnya->next;
    }
    F->laguAdd = L;
    F->prev = sebelumnya;
    F->next = NULL;
    *tautan = F;
    L->star++;
    return true;
}

/* I.S. U boleh NULL dan lagu yang dirujuk relasi masih hidup.
   F.S. Jika ditemukan, relasi pertama yang cocok dilepas dan star turun satu. */
bool removeFromFav(addressUser U, int id)
{
    addressUserFav F = U ? U->userFavAdd : NULL;
    while (F && F->laguAdd->idLagu != id) {
        F = F->next;
    }
    if (!F) {
        return false;
    }

    if (F->prev) {
        F->prev->next = F->next;
    } else {
        U->userFavAdd = F->next;
    }
    if (F->next) {
        F->next->prev = F->prev;
    }
    F->laguAdd->star--;
    free(F);
    return true;
}

/* I.S. U boleh NULL.
   F.S. Mengembalikan jumlah relasi pada playlist U. */
size_t countPlaylist(addressUser U)
{
    size_t jumlah = 0;
    for (addressUserFav F = U ? U->userFavAdd : NULL; F; F = F->next) {
        jumlah++;
    }
    return jumlah;
}

/* I.S. U boleh NULL dan durasi lagu dinyatakan dalam detik.
   F.S. Mengembalikan total detik playlist atau 0 untuk playlist kosong. */
long long totalDurasiPlaylist(addressUser U)
{
    long long total = 0;
    for (addressUserFav F = U ? U->userFavAdd : NULL; F; F = F->next) {
        total += F->laguAdd->durasi;
    }
    return total;
}

/* I.S. U boleh NULL.
   F.S. Menampilkan urutan playlist dan total durasi dalam menit serta detik. */
void tampilPlaylistUser(addressUser U)
{
    addressUserFav awal = U ? U->userFavAdd : NULL;
    if (!awal) {
        puts("Playlist kosong.");
    }
    size_t nomor = 1;
    for (addressUserFav F = awal; F; F = F->next) {
        printf("%zu. ", nomor++);
        tampilLagu(F->laguAdd);
    }
    long long detik = totalDurasiPlaylist(U);
    printf("Total durasi: %lld:%02lld\n", detik / 60, detik % 60);
}

/* I.S. U valid dan lagu dalam playlist masih hidup.
   F.S. Playlist kosong dan star disesuaikan pada setiap lagu terkait. */
void freePlaylist(addressUser U)
{
    while (U->userFavAdd) {
        addressUserFav F = U->userFavAdd;
        U->userFavAdd = F->next;
        F->laguAdd->star--;
        free(F);
    }
}
