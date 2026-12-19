# Topik 6 - Playlist Layanan Streaming Musik (MLL-01)

## Deskripsi

Pengguna dapat menyimpan banyak lagu ke playlist-nya, dan satu lagu dapat disimpan oleh banyak pengguna.

## Struktur Data

- Parent  : Pengguna (userId, username, pass, nama, tipeAkun)
- Child   : Lagu (idLagu, judul, penyanyi, genre, durasi, star)
- Relasi  : list relasi di dalam parent yang menunjuk ke lagu
- BST     : Katalog lagu dengan key idLagu (menyimpan jumlahDiputar)

---

## Data Structure

userData {
    userId          : int
    username        : string
    pass            : string
    nama            : string
    tipeAkun        : string
    userFavAdd      : addressUserFav
    nextUser        : addressUser
    prevUser        : addressUser
}

userFav {
    laguAdd         : addressLagu
    next            : addressUserFav
    prev            : addressUserFav
}

lagu {
    idLagu          : int
    judul           : string
    penyanyi        : string
    genre           : string
    durasi          : int
    star            : int
    nextLagu        : addressLagu
    nodeRating      : addressBST
}

BSTNode {
    idLagu          : int
    jumlahDiputar   : int
    lagu            : addressLagu
    left            : addressBST
    right           : addressBST
}

genre {
    namaGenre       : string
    LaguAdd         : addressLaguRef
    next            : addressGenre
}

penyanyi {
    namaPenyanyi    : string
    laguAdd         : addressLaguRef
    next            : addressPenyanyi
}

LaguRef {
    lagu            : addressLagu
    next            : addressLaguRef
}

---

## Add Function

createLagu {
    alokasi Lagu baru
    isi idLagu, judul, penyanyi, genre, durasi
    jumlahDiputar = 0, star = 0
    nextLagu = NULL, nodeRating = NULL
}

addLagu {
    append ke list Lagu (insert last, singly)
    insert ke BST katalog (jumlahDiputar = 0)
    auto-create genre (insert first) + addLaguRef
    auto-create penyanyi (insert first) + addLaguRef
    set lagu.nodeRating = node BST
}

createUser {
    alokasi UserData baru
    isi userId, username, pass, nama, tipeAkun
    userFavAdd = NULL
    nextUser = NULL, prevUser = NULL
}

addUser {
    append ke list User (insert last, doubly)
    tautkan prevUser/nextUser
}

addToFav {
    cek inPlaylist (anti-duplikat)
    append UserFav ke akhir playlist user (insert last, doubly)
    modifikasi jumlah star di lagu (star++)
}

removeFromFav {
    delete first node relasi yang cocok dengan idLagu
    modifikasi star di lagu (star--)
}

addGenre {
    jika sudah ada -> return existing
    jika belum -> insert first, node baru
}

addPenyanyi {
    jika sudah ada -> return existing
    jika belum -> insert first, node baru
}

addLaguRef {
    insert first LaguRef ke head list
}

bstInsert {
    insert node ke BST (key = idLagu)
    jumlahDiputar = 0
}

---

## Menampilkan Function

tampilLaguAll {
    traversal list Lagu (singly)
    print [id] judul - penyanyi | genre | durasi | star | putar
}

tampilGenre {
    traversal list Genre (singly)
    untuk tiap genre: hitung lagu via LaguRef
    print namaGenre + jumlah lagu
}

tampilPenyanyi {
    traversal list Penyanyi (singly)
    untuk tiap penyanyi: hitung lagu via LaguRef
    print namaPenyanyi + jumlah lagu
}

tampilLaguByGenre {
    findGenre(namaGenre)
    traversal LaguRef milik genre
    print tiap lagu
}

tampilLaguByPenyanyi {
    findPenyanyi(namaPenyanyi)
    traversal LaguRef milik penyanyi
    print tiap lagu
}

tampilPlaylistUser {
    traversal playlist user (userFavAdd, doubly)
    print urutan lagu
    print total durasi
}

---

## Algo (Void Perhitungan)

playLagu {
    bstSearch(katalogRoot, idLagu)
    jika tidak ketemu -> print "tidak ditemukan"
    jika ketemu:
        node.jumlahDiputar++
        lagu.nodeRating.jumlahDiputar++
    print judul + penyanyi + jumlahDiputar
}

tampilPalingBanyakDisimpan {
    traversal list Lagu
    lacak best = lagu dengan star tertinggi
    print best
}

rekomendasi {
    cari lagu favorit di playlist user (star tertinggi)
    ambil genre favorit
    findGenre(genre)
    traversal LaguRef genre
    untuk tiap lagu yang belum ada di playlist user -> print
}

totalDurasiPlaylist {
    traversal playlist user (userFavAdd)
    sum durasi setiap lagu
    return total
}

shufflePlaylist {
    hitung n = panjang playlist user
    jika n < 2 -> return
    salin node ke array
    Fisher-Yates shuffle
    print urutan acak (data asli tidak berubah)
}

tampilTrending5 {
    collectBST ke array (inorder)
    sort array by jumlahDiputar DESC
    print 5 elemen teratas
}

tampilLaguSama {
    traversal playlist A
    jika lagu ada di playlist B -> print
}

countIntersection {
    traversal playlist A
    hitung lagu yang ada di playlist B
    return count
}

getGenreDominan {
    untuk tiap lagu di playlist user:
        hitung berapa lagu lain dengan genre sama
    return genre dengan count max
}

getPenyanyiDominan {
    untuk tiap lagu di playlist user:
        hitung berapa lagu lain dengan penyanyi sama
    return penyanyi dengan count max
}

getTopUsers {
    untuk tiap user != active:
        hitung irisan playlist
    filter yang irisan > 0
    sort by irisan DESC
    return top maxN
}

countSavedByTop {
    untuk i = 0 to nTop-1:
        jika top[i] simpan lagu L -> c++
    return c
}

rekomendasiBerbobot {
    getGenreDominan(U) -> gDom
    getPenyanyiDominan(U) -> pDom
    getTopUsers(U) -> top10
    untuk tiap lagu L di laguHead:
        jika L sudah ada di playlist U -> skip
        gm = (L.genre == gDom) ? 1 : 0
        pm = (L.penyanyi == pDom) ? 1 : 0
        ir = countSavedByTop(L, top10)
        jika ir >= 1:
            skor = 3*gm + 2*pm + (L.star + 5)*(ir/10)
            simpan ke array cand
    sort cand by skor DESC
    print top-10 + detail (gM, pM, irisan)
}

---

## Finder

findLagu(laguHead, id)           -> traversal list Lagu, return node / NULL
findUser(userHead, username)     -> traversal list User, return node / NULL
findGenre(genreHead, nama)       -> traversal list Genre, return node / NULL
findPenyanyi(penyanyiHead, nama) -> traversal list Penyanyi, return node / NULL
inPlaylist(U, idLagu)            -> traversal userFavAdd, return 1 / 0
bstSearch(root, id)              -> traverse BST, return node / NULL

---

## Operasi BST

bstInsert(root, L)        -> insert node ke BST (key = idLagu)
bstSearch(root, id)       -> cari node by idLagu
collectBST(root, arr, n)  -> inorder traversal ke array
bstInorder(root)          -> cetak BST inorder

---

## Fungsionalitas Khusus (Wajib)

1. Memutar lagu (menambah jumlah diputar di BST) -> playLagu
2. Menampilkan lagu yang paling banyak disimpan pengguna -> tampilPalingBanyakDisimpan
3. Rekomendasi sederhana: menampilkan lagu bergenre sama dengan lagu terbanyak di playlist pengguna yang belum ia simpan -> rekomendasi
4. Menampilkan total durasi playlist seorang pengguna -> totalDurasiPlaylist

## Fungsionalitas Saran (Opsional)

1. Mode acak (shuffle) saat memutar playlist -> shufflePlaylist
2. Daftar 5 lagu trending berdasarkan jumlah diputar -> tampilTrending5
3. Menampilkan lagu yang sama-sama disimpan oleh dua pengguna -> tampilLaguSama

---

## Constraint (Ketentuan TUBES)

(a) Dilarang memodifikasi ADT dasar List yang sudah ditentukan
    - User : doubly linked (nextUser/prevUser)
    - Lagu : singly linked (nextLagu)
    - Tidak ada field ekstra seperti Last

(b) Modifikasi elemen list yang digunakan sebagai pointer dari List Child atau Relasi diperbolehkan
    - UserFav.laguAdd      -> pointer ke Lagu
    - Lagu.nodeRating      -> pointer ke BST
    - GenreNode.LaguAdd    -> pointer ke LaguRef
    - PenyanyiNode.laguAdd -> pointer ke LaguRef

(c) Proses penambahan elemen harus dibuat berbeda pada setiap list
    - Insert LAST  : User, Lagu, UserFav
    - Insert FIRST : Genre, Penyanyi, LaguRef

(d) Proses penghapusan elemen untuk delete first atau delete last menyesuaikan kebutuhan
    - removeFromFav : delete first matching idLagu

(e) Program terdiri atas beberapa file: satu main program dan beberapa file header dan implementasinya
    - adt.h
    - list_user.c, list_lagu.c, list_relasi.c
    - bst.c, fitur.c, main.c

(f) Tidak diperkenankan menggunakan break atau return di dalam perulangan
    Library tambahan yang diperbolehkan: I/O, String, Boolean, Random Number Generation
    - Loop pakai flag boolean
    - Library: stdio.h, stdlib.h, string.h, stdbool.h
    - Tanpa time.h

(g) Subprogram yang dibuat harus menggunakan parameter, dan tidak boleh di-bypass menggunakan variabel global
    - Semua list head didefinisikan lokal di main()
    - Diteruskan via parameter addressX / addressX*

(h) Lengkapi setiap subprogram dengan spesifikasi Initial State (I.S.) dan Final State (F.S.)
    - Setiap prototipe punya IS & FS