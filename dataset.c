#include "dataset.h"
#include "input.h"

/* I.S. baris dapat ditulis dan kolom dapat menampung kapasitas pointer.
   F.S. Memisahkan kolom pada karakter |, atau mengembalikan 0 bila melebihi kapasitas. */
static size_t pisahkanKolom(char *baris, char *kolom[], size_t kapasitas)
{
    size_t jumlah = 1;
    kolom[0] = baris;
    while (*baris && jumlah <= kapasitas) {
        if (*baris == '|') {
            *baris = '\0';
            if (jumlah < kapasitas) {
                kolom[jumlah] = baris + 1;
            }
            jumlah++;
        }
        baris++;
    }
    return jumlah <= kapasitas ? jumlah : 0;
}

/* I.S. kolom memuat enam field lagu dan koleksi valid.
   F.S. Jika data valid, lagu terdaftar pada katalog dan indeks terkait. */
static bool muatLagu(char *kolom[], Koleksi *koleksi)
{
    int id, durasi;
    if (!parseInt(kolom[1], 1, MAX_NILAI_INT, &id) ||
        !parseInt(kolom[5], 1, MAX_NILAI_INT, &durasi)) {
        return false;
    }
    addressLagu L = createLagu(id, kolom[2], kolom[3], kolom[4], durasi);
    if (!addLagu(&koleksi->lagu, &koleksi->katalog, &koleksi->genres,
                 &koleksi->penyanyi, L)) {
        free(L);
        return false;
    }
    return true;
}
