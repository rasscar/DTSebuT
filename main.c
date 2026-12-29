#include "menu.h"

/* I.S. koleksi valid dan semua daftar masih dapat ditelusuri.
   F.S. Relasi, indeks, node BST, dan lagu dibebaskan dalam urutan kepemilikan. */
static void tutupKoleksi(Koleksi *koleksi)
{
    freeUsers(&koleksi->users);
    freeGenres(&koleksi->genres);
    freePenyanyi(&koleksi->penyanyi);
    freeBST(&koleksi->katalog);
    freeLagu(&koleksi->lagu);
}

/* I.S. Program menerima nol atau satu argumen path dataset.
   F.S. Menjalankan menu, membebaskan koleksi, lalu mengembalikan status keluar. */
int main(int argc, char *argv[])
{
    if (argc > 2) {
        fprintf(stderr, "Penggunaan: %s [dataset.txt]\n", argv[0]);
        return EXIT_FAILURE;
    }

    Koleksi koleksi = {NULL, NULL, NULL, NULL, NULL};
    bool siap = argc == 1 || muatDataset(argv[1], &koleksi);
    if (siap) {
        jalankanMenu(&koleksi);
    }
    tutupKoleksi(&koleksi);
    return siap && !ferror(stdin) ? EXIT_SUCCESS : EXIT_FAILURE;
}
