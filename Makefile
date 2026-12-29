CC ?= cc
CFLAGS ?= -std=c11 -Wall -Wextra -Werror -pedantic
SOURCES = main.c menu.c dataset.c input.c list_lagu.c klasifikasi.c bst.c \
          list_user.c list_relasi.c fitur.c rekomendasi.c
HEADERS = adt.h menu.h dataset.h input.h

playlist: $(SOURCES) $(HEADERS)
	$(CC) $(CPPFLAGS) $(CFLAGS) $(SOURCES) $(LDFLAGS) $(LDLIBS) -o $@

.PHONY: clean
clean:
	$(RM) playlist
