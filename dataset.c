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
