#include "input.h"

/* I.S. teks berupa string berterminator NUL atau NULL.
   F.S. true jika teks tidak kosong, tidak hanya spasi, dan muat di kapasitas. */
bool teksValid(const char *teks, size_t kapasitas)
{
    return teks && strlen(teks) < kapasitas &&
           teks[strspn(teks, " \t\r\n")] != '\0';
}
