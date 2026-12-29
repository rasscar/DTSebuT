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

/* I.S. kolom memuat enam field pengguna dan koleksi valid.
   F.S. Jika data valid, pengguna masuk ke daftar pengguna. */
static bool muatUser(char *kolom[], Koleksi *koleksi)
{
    int id;
    if (!parseInt(kolom[1], 1, MAX_NILAI_INT, &id)) {
        return false;
    }
    addressUser U = createUser(id, kolom[2], kolom[3], kolom[4], kolom[5]);
    if (!addUser(&koleksi->users, U)) {
        free(U);
        return false;
    }
    return true;
}

/* I.S. kolom memuat tiga field relasi dan koleksi valid.
   F.S. Jika pengguna serta lagu sudah ada, relasi baru ditambahkan. */
static bool muatRelasi(char *kolom[], Koleksi *koleksi)
{
    int id;
    if (!parseInt(kolom[2], 1, MAX_NILAI_INT, &id)) {
        return false;
    }
    addressUser U = findUser(koleksi->users, kolom[1]);
    addressLagu L = findLagu(koleksi->lagu, id);
    return addToFav(U, L);
}

/* I.S. baris dapat ditulis dan koleksi valid.
   F.S. Menambahkan satu record L, U, atau P yang valid. */
static bool muatRecord(char *baris, Koleksi *koleksi)
{
    char *kolom[6];
    size_t jumlah = pisahkanKolom(baris, kolom, sizeof kolom / sizeof kolom[0]);
    if (jumlah == 6 && strcmp(kolom[0], "L") == 0) {
        return muatLagu(kolom, koleksi);
    }
    if (jumlah == 6 && strcmp(kolom[0], "U") == 0) {
        return muatUser(kolom, koleksi);
    }
    if (jumlah == 3 && strcmp(kolom[0], "P") == 0) {
        return muatRelasi(kolom, koleksi);
    }
    return false;
}

/* I.S. path valid dan koleksi telah diinisialisasi.
   F.S. Baris valid dimuat; true jika file selesai dibaca. Baris yang ditolak dilaporkan. */
bool muatDataset(const char *path, Koleksi *koleksi)
{
    FILE *file = fopen(path, "r");
    if (!file) {
        fprintf(stderr, "Dataset tidak bisa dibuka: %s\n", path);
        return false;
    }

    char baris[4 * MAX_STR];
    size_t nomor = 0;
    size_t dimuat = 0;
    size_t ditolak = 0;
    StatusBaris status = bacaBaris(file, baris, sizeof baris);
    while (status != BARIS_BERHENTI) {
        nomor++;
        if (status == BARIS_PANJANG) {
            fprintf(stderr, "%s baris %zu: terlalu panjang.\n", path, nomor);
            ditolak++;
        } else {
            char *awal = baris + strspn(baris, " \t");
            if (*awal && *awal != '#') {
                if (muatRecord(awal, koleksi)) {
                    dimuat++;
                } else {
                    fprintf(stderr, "%s baris %zu: record ditolak.\n", path, nomor);
                    ditolak++;
                }
            }
        }
        status = bacaBaris(file, baris, sizeof baris);
    }

    bool berhasil = !ferror(file);
    if (fclose(file) != 0) {
        berhasil = false;
    }
    if (berhasil) {
        printf("Dataset: %zu record dimuat, %zu ditolak.\n", dimuat, ditolak);
    } else {
        fprintf(stderr, "Gagal membaca dataset: %s\n", path);
    }
    return berhasil;
}
