#include "adt.h"

/* I.S. Program uji menerima argumen eksekusi standar.
   F.S. Memeriksa tambah, pencarian ID, dan pelepasan katalog sederhana. */
int main(int argc, char *argv[])
{
    (void)argc;
    (void)argv;
    addressLagu lagu = NULL;
    addressBST katalog = NULL;
    addressGenre genres = NULL;
    addressPenyanyi penyanyi = NULL;
    addressLagu baru = createLagu(10, "Peta Langit", "Garis Utara", "Elektronik", 245);
    if (!addLagu(&lagu, &katalog, &genres, &penyanyi, baru)) {
        free(baru);
        return EXIT_FAILURE;
    }
    bool valid = findLagu(lagu, 10) == baru && !findLagu(lagu, 11) &&
                 bstSearch(katalog, 10) == baru->nodeRating && countLagu(lagu) == 1;
    tampilLaguAll(lagu);
    freeGenres(&genres);
    freePenyanyi(&penyanyi);
    freeBST(&katalog);
    freeLagu(&lagu);
    return valid && !lagu ? EXIT_SUCCESS : EXIT_FAILURE;
}
