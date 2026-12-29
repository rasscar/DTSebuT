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
