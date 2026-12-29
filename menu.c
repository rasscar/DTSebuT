#include "menu.h"
#include "input.h"

/* I.S. out adalah stream keluaran yang valid.
   F.S. Pilihan menu 0–17 ditampilkan. */
static void tampilMenu(FILE *out)
{
    fputs("\n=== Playlist Layanan Streaming Musik ===\n"
          " 1. Tambah lagu                 2. Katalog lagu\n"
          " 3. Daftar genre                 4. Lagu per genre\n"
          " 5. Daftar penyanyi              6. Lagu per penyanyi\n"
          " 7. Tambah pengguna              8. Daftar pengguna\n"
          " 9. Simpan ke playlist          10. Hapus dari playlist\n"
          "11. Playlist dan total durasi   12. Putar lagu\n"
          "13. Lagu paling banyak disimpan 14. Rekomendasi\n"
          "15. Acak playlist               16. Lima lagu trending\n"
          "17. Bandingkan dua playlist      0. Keluar\n", out);
}

/* I.S. head boleh NULL dan prompt valid.
   F.S. Membaca username dan mengembalikan pengguna yang cocok atau NULL. */
static addressUser pilihUser(addressUser head, const char *prompt)
{
    char username[MAX_SHORT];
    if (!bacaTeks(prompt, username, sizeof username)) {
        return NULL;
    }
    addressUser U = findUser(head, username);
    if (!U) {
        puts("Pengguna tidak ditemukan.");
    }
    return U;
}

/* I.S. koleksi valid.
   F.S. Membaca data dan memasukkan satu lagu baru jika seluruh data valid. */
static void menuTambahLagu(Koleksi *koleksi)
{
    int id, durasi;
    char judul[MAX_STR], penyanyi[MAX_STR], genre[MAX_SHORT];
    if (!bacaInt("ID lagu: ", 1, MAX_NILAI_INT, &id)) {
        return;
    }
    if (findLagu(koleksi->lagu, id)) {
        puts("ID lagu sudah digunakan.");
        return;
    }
    if (!bacaTeks("Judul: ", judul, sizeof judul) ||
        !bacaTeks("Penyanyi: ", penyanyi, sizeof penyanyi) ||
        !bacaTeks("Genre: ", genre, sizeof genre) ||
        !bacaInt("Durasi (detik): ", 1, MAX_NILAI_INT, &durasi)) {
        return;
    }
    addressLagu L = createLagu(id, judul, penyanyi, genre, durasi);
    if (addLagu(&koleksi->lagu, &koleksi->katalog, &koleksi->genres,
                &koleksi->penyanyi, L)) {
        puts("Lagu ditambahkan.");
    } else {
        free(L);
        puts("Gagal menambahkan lagu.");
    }
}

/* I.S. head menunjuk ke daftar pengguna.
   F.S. Membaca data dan menambahkan pengguna jika ID dan username unik. */
static void menuTambahUser(addressUser *head)
{
    int id;
    char username[MAX_SHORT], pass[MAX_SHORT], nama[MAX_STR], tipe[MAX_TIPE];
    if (!bacaInt("ID pengguna: ", 1, MAX_NILAI_INT, &id)) {
        return;
    }
    if (findUserById(*head, id)) {
        puts("ID pengguna sudah digunakan.");
        return;
    }
    if (!bacaTeks("Username: ", username, sizeof username)) {
        return;
    }
    if (findUser(*head, username)) {
        puts("Username sudah digunakan.");
        return;
    }
    if (!bacaTeks("Kata sandi demo: ", pass, sizeof pass) ||
        !bacaTeks("Nama lengkap: ", nama, sizeof nama) ||
        !bacaTeks("Tipe akun: ", tipe, sizeof tipe)) {
        return;
    }
    addressUser U = createUser(id, username, pass, nama, tipe);
    if (addUser(head, U)) {
        puts("Pengguna ditambahkan.");
    } else {
        free(U);
        puts("Gagal menambahkan pengguna.");
    }
}

/* I.S. koleksi valid. hapus memilih operasi hapus atau simpan.
   F.S. Memperbarui relasi yang diminta jika pengguna dan ID valid. */
static void menuUbahPlaylist(Koleksi *koleksi, bool hapus)
{
    addressUser U = pilihUser(koleksi->users, "Username: ");
    int id;
    if (!U || !bacaInt("ID lagu: ", 1, MAX_NILAI_INT, &id)) {
        return;
    }
    if (hapus) {
        puts(removeFromFav(U, id) ? "Lagu dihapus dari playlist." :
                                   "Lagu tidak ada di playlist.");
        return;
    }

    addressLagu L = findLagu(koleksi->lagu, id);
    if (!L) {
        puts("Lagu tidak ditemukan.");
    } else if (inPlaylist(U, id)) {
        puts("Lagu sudah ada di playlist.");
    } else {
        puts(addToFav(U, L) ? "Lagu disimpan." : "Gagal menyimpan lagu.");
    }
}

/* I.S. koleksi valid.
   F.S. Menampilkan jenis rekomendasi yang diminta untuk pengguna pilihan. */
static void menuRekomendasi(Koleksi *koleksi)
{
    addressUser U = pilihUser(koleksi->users, "Username: ");
    int jenis;
    if (U && bacaInt("1. Genre favorit | 2. Berbobot | 3. Populer: ", 1, 3, &jenis)) {
        if (jenis == 1) {
            rekomendasi(koleksi->lagu, koleksi->genres, U);
        } else if (jenis == 2) {
            rekomendasiBerbobot(koleksi->lagu, koleksi->users, U);
        } else {
            tampilPopulerBelumDisimpan(koleksi->katalog, koleksi->lagu, U);
        }
    }
}

/* I.S. head boleh NULL.
   F.S. Menampilkan lagu yang sama untuk dua pengguna pilihan. */
static void menuIrisan(addressUser head)
{
    addressUser A = pilihUser(head, "Username pertama: ");
    if (A) {
        addressUser B = pilihUser(head, "Username kedua: ");
        if (B) {
            tampilLaguSama(A, B);
        }
    }
}

/* I.S. koleksi valid dan pilihan berada di antara 1 dan 8.
   F.S. Menjalankan perintah data lagu, genre, penyanyi, atau pengguna. */
static void menuKatalog(Koleksi *koleksi, int pilihan)
{
    char nama[MAX_STR];
    if (pilihan == 1) {
        menuTambahLagu(koleksi);
    } else if (pilihan == 2) {
        tampilLaguAll(koleksi->lagu);
    } else if (pilihan == 3) {
        tampilGenre(koleksi->genres);
    } else if (pilihan == 4) {
        if (bacaTeks("Genre: ", nama, MAX_SHORT)) {
            tampilLaguByGenre(koleksi->genres, nama);
        }
    } else if (pilihan == 5) {
        tampilPenyanyi(koleksi->penyanyi);
    } else if (pilihan == 6) {
        if (bacaTeks("Penyanyi: ", nama, sizeof nama)) {
            tampilLaguByPenyanyi(koleksi->penyanyi, nama);
        }
    } else if (pilihan == 7) {
        menuTambahUser(&koleksi->users);
    } else if (pilihan == 8) {
        tampilUserAll(koleksi->users);
    }
}

/* I.S. koleksi valid dan pilihan berada di antara 9 dan 17.
   F.S. Menjalankan perintah playlist, putar lagu, rekomendasi, atau trending. */
static void menuPlaylist(Koleksi *koleksi, int pilihan)
{
    if (pilihan == 9 || pilihan == 10) {
        menuUbahPlaylist(koleksi, pilihan == 10);
    } else if (pilihan == 11 || pilihan == 15) {
        addressUser U = pilihUser(koleksi->users, "Username: ");
        if (U && pilihan == 11) {
            tampilPlaylistUser(U);
        } else if (U) {
            int seed;
            if (bacaInt("Seed acak: ", 0, MAX_NILAI_INT, &seed)) {
                shufflePlaylist(U, (unsigned int)seed);
            }
        }
    } else if (pilihan == 12) {
        int id;
        if (bacaInt("ID lagu: ", 1, MAX_NILAI_INT, &id)) {
            playLagu(koleksi->katalog, id);
        }
    } else if (pilihan == 13) {
        tampilPalingBanyakDisimpan(koleksi->lagu);
    } else if (pilihan == 14) {
        menuRekomendasi(koleksi);
    } else if (pilihan == 16) {
        tampilTrending5(koleksi->katalog, koleksi->lagu);
    } else if (pilihan == 17) {
        menuIrisan(koleksi->users);
    }
}

/* I.S. koleksi telah diinisialisasi dan stdin siap dibaca.
   F.S. Menu memproses pilihan hingga pengguna memilih 0 atau input berakhir. */
void jalankanMenu(Koleksi *koleksi)
{
    bool running = true;
    while (running) {
        tampilMenu(stdout);
        int pilihan;
        if (bacaInt("Pilihan: ", 0, 17, &pilihan)) {
            if (pilihan == 0) {
                running = false;
            } else if (pilihan <= 8) {
                menuKatalog(koleksi, pilihan);
            } else {
                menuPlaylist(koleksi, pilihan);
            }
        }
        if (feof(stdin) || ferror(stdin)) {
            running = false;
        }
    }
}
