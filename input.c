#include "input.h"

/* I.S. stream valid dan kapasitas out antara 2 dan MAX_NILAI_INT byte.
   F.S. Membaca satu baris tanpa akhir LF/CRLF, atau melaporkan panjang/akhir input. */
StatusBaris bacaBaris(FILE *stream, char *out, size_t kapasitas)
{
    if (!fgets(out, (int)kapasitas, stream)) {
        return BARIS_BERHENTI;
    }

    size_t akhir = strlen(out);
    if (akhir > 0 && out[akhir - 1] == '\n') {
        akhir--;
    } else if (!feof(stream)) {
        int karakter = fgetc(stream);
        if (karakter == '\r') {
            karakter = fgetc(stream);
        }
        if (karakter != '\n' && karakter != EOF) {
            while (karakter != '\n' && karakter != EOF) {
                karakter = fgetc(stream);
            }
            return BARIS_PANJANG;
        }
    }
    if (ferror(stream)) {
        return BARIS_BERHENTI;
    }
    if (akhir > 0 && out[akhir - 1] == '\r') {
        akhir--;
    }
    out[akhir] = '\0';
    return BARIS_OK;
}

/* I.S. teks berupa string berterminator NUL atau NULL.
   F.S. true jika teks tidak kosong, tidak hanya spasi, dan muat di kapasitas. */
bool teksValid(const char *teks, size_t kapasitas)
{
    return teks && strlen(teks) < kapasitas &&
           teks[strspn(teks, " \t\r\n")] != '\0';
}

/* I.S. teks dan nilai valid, dengan 0 <= min <= max.
   F.S. Menyimpan bilangan desimal dalam rentang jika valid. */
bool parseInt(const char *teks, int min, int max, int *nilai)
{
    const char *awal = teks + strspn(teks, " \t");
    if (*awal < '0' || *awal > '9') {
        return false;
    }
    char *akhir = NULL;
    unsigned long hasil = strtoul(awal, &akhir, 10);
    akhir += strspn(akhir, " \t");
    if (*akhir != '\0' || hasil < (unsigned long)min || hasil > (unsigned long)max) {
        return false;
    }
    *nilai = (int)hasil;
    return true;
}

/* I.S. prompt valid. out punya ruang sesuai dengan kapasitas.
   F.S. Membaca teks dari stdin dan melaporkan apakah isinya valid. */
bool bacaTeks(const char *prompt, char *out, size_t kapasitas)
{
    fputs(prompt, stdout);
    fflush(stdout);
    StatusBaris status = bacaBaris(stdin, out, kapasitas);
    if (status == BARIS_PANJANG) {
        puts("Input terlalu panjang.");
    } else if (status == BARIS_OK && !teksValid(out, kapasitas)) {
        puts("Input tidak boleh kosong.");
        return false;
    }
    return status == BARIS_OK;
}

/* I.S. prompt dan nilai valid dengan 0 <= min <= max.
   F.S. Membaca bilangan dalam rentang dari stdin dan melaporkan hasilnya. */
bool bacaInt(const char *prompt, int min, int max, int *nilai)
{
    char buffer[MAX_STR];
    if (!bacaTeks(prompt, buffer, sizeof buffer)) {
        return false;
    }
    if (!parseInt(buffer, min, max, nilai)) {
        printf("Masukkan angka antara %d dan %d.\n", min, max);
        return false;
    }
    return true;
}
