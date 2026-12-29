#include "adt.h"
#include "input.h"

/* I.S. Daftar genre boleh kosong dan nama valid.
   F.S. Mengembalikan genre yang cocok atau NULL. */
addressGenre findGenre(addressGenre head, const char *nama)
{
    while (head && strcmp(head->namaGenre, nama) != 0) {
        head = head->next;
    }
    return head;
}

/* I.S. head valid dan nama berupa string berterminator NUL.
   F.S. Mengembalikan genre yang cocok, genre baru di awal, atau NULL jika gagal. */
addressGenre addGenre(addressGenre *head, const char *nama)
{
    if (!teksValid(nama, MAX_SHORT)) {
        return NULL;
    }
    addressGenre g = findGenre(*head, nama);
    if (!g) {
        g = (addressGenre)malloc(sizeof *g);
        if (g) {
            strcpy(g->namaGenre, nama);
            g->LaguAdd = NULL;
            g->next = *head;
            *head = g;
        }
    }
    return g;
}

/* I.S. Daftar penyanyi boleh kosong dan nama valid.
   F.S. Mengembalikan penyanyi yang cocok atau NULL. */
addressPenyanyi findPenyanyi(addressPenyanyi head, const char *nama)
{
    while (head && strcmp(head->namaPenyanyi, nama) != 0) {
        head = head->next;
    }
    return head;
}

/* I.S. head valid dan nama berupa string berterminator NUL.
   F.S. Mengembalikan penyanyi yang cocok, penyanyi baru di awal, atau NULL jika gagal. */
addressPenyanyi addPenyanyi(addressPenyanyi *head, const char *nama)
{
    if (!teksValid(nama, MAX_STR)) {
        return NULL;
    }
    addressPenyanyi p = findPenyanyi(*head, nama);
    if (!p) {
        p = (addressPenyanyi)malloc(sizeof *p);
        if (p) {
            strcpy(p->namaPenyanyi, nama);
            p->laguAdd = NULL;
            p->next = *head;
            *head = p;
        }
    }
    return p;
}

/* I.S. head valid dan L menunjuk ke lagu yang masih hidup.
   F.S. Referensi baru berada di awal daftar jika berhasil. */
bool addLaguRef(addressLaguRef *head, addressLagu L)
{
    addressLaguRef ref = (addressLaguRef)malloc(sizeof *ref);
    if (!ref) {
        return false;
    }
    ref->lagu = L;
    ref->next = *head;
    *head = ref;
    return true;
}

/* I.S. Daftar referensi boleh kosong.
   F.S. Mengembalikan jumlah referensi. */
static size_t countRefs(addressLaguRef head)
{
    size_t jumlah = 0;
    for (addressLaguRef ref = head; ref; ref = ref->next) {
        jumlah++;
    }
    return jumlah;
}

/* I.S. Daftar genre boleh kosong.
   F.S. Daftar genre dan jumlah lagu per genre ditampilkan. */
void tampilGenre(addressGenre head)
{
    if (!head) {
        puts("Daftar genre kosong.");
    }
    for (addressGenre g = head; g; g = g->next) {
        printf("%s (%zu lagu)\n", g->namaGenre, countRefs(g->LaguAdd));
    }
}

/* I.S. Daftar penyanyi boleh kosong.
   F.S. Daftar penyanyi dan jumlah lagu per penyanyi ditampilkan. */
void tampilPenyanyi(addressPenyanyi head)
{
    if (!head) {
        puts("Daftar penyanyi kosong.");
    }
    for (addressPenyanyi p = head; p; p = p->next) {
        printf("%s (%zu lagu)\n", p->namaPenyanyi, countRefs(p->laguAdd));
    }
}

/* I.S. Daftar referensi boleh kosong dan setiap lagu masih hidup.
   F.S. Detail lagu pada daftar ditampilkan. */
static void tampilRefs(addressLaguRef head)
{
    if (!head) {
        puts("Belum ada lagu.");
    }
    for (addressLaguRef ref = head; ref; ref = ref->next) {
        tampilLagu(ref->lagu);
    }
}

/* I.S. Daftar genre boleh kosong dan nama valid.
   F.S. Lagu milik genre atau pesan pencarian ditampilkan. */
void tampilLaguByGenre(addressGenre head, const char *nama)
{
    addressGenre g = findGenre(head, nama);
    if (g) {
        tampilRefs(g->LaguAdd);
    } else {
        puts("Genre tidak ditemukan.");
    }
}

/* I.S. Daftar penyanyi boleh kosong dan nama valid.
   F.S. Lagu milik penyanyi atau pesan pencarian ditampilkan. */
void tampilLaguByPenyanyi(addressPenyanyi head, const char *nama)
{
    addressPenyanyi p = findPenyanyi(head, nama);
    if (p) {
        tampilRefs(p->laguAdd);
    } else {
        puts("Penyanyi tidak ditemukan.");
    }
}

/* I.S. Daftar referensi boleh kosong.
   F.S. Hanya node referensi yang dilepas. */
static void freeRefs(addressLaguRef head)
{
    while (head) {
        addressLaguRef lama = head;
        head = lama->next;
        free(lama);
    }
}

/* I.S. head menunjuk ke daftar genre.
   F.S. Genre dan referensinya dilepas. Lagu tetap hidup dan *head menjadi NULL. */
void freeGenres(addressGenre *head)
{
    while (*head) {
        addressGenre g = *head;
        *head = g->next;
        freeRefs(g->LaguAdd);
        free(g);
    }
}

/* I.S. head menunjuk ke daftar penyanyi.
   F.S. Penyanyi dan referensinya dilepas. Lagu tetap hidup dan *head menjadi NULL. */
void freePenyanyi(addressPenyanyi *head)
{
    while (*head) {
        addressPenyanyi p = *head;
        *head = p->next;
        freeRefs(p->laguAdd);
        free(p);
    }
}
