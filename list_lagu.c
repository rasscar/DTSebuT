#include "adt.h"
#include "input.h"

/* I.S. Katalog boleh kosong dan id berisi ID lagu.
   F.S. Mengembalikan lagu dengan ID tersebut atau NULL. */
addressLagu findLagu(addressLagu head, int id)
{
    while (head && head->idLagu != id) {
        head = head->nextLagu;
    }
    return head;
}
