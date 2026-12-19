# Playlist Layanan Streaming Musik (MLL-01)

Topik 6 — Multi-Linked List + BST Katalog Lagu.

Pengguna dapat menyimpan banyak lagu ke playlist-nya, dan satu lagu dapat disimpan oleh banyak pengguna.

---

## Struktur Data

- **Parent** : `UserData` (doubly linked) — userId, username, pass, nama, tipeAkun
- **Child**  : `Lagu` (singly linked) — idLagu, judul, penyanyi, genre, durasi, star
- **Relasi** : `UserFav` (doubly linked, embedded di user via `userFavAdd`)
- **BST**    : `BSTNode` (key = idLagu, simpan jumlahDiputar)
- **Helper** : `GenreNode`, `PenyanyiNode`, `LaguRef`

---

## Diagram Terpadu — Data + Algo + Flow

```mermaid
flowchart TB
    %% ============================================================
    %% PLAYLIST STREAMING MUSIK (MLL-01)
    %% MEGA DIAGRAM : SEMUA FUNGSI + DATA + FLOW DETAIL
    %% ============================================================

    %% ============================================================
    %% DRIVER
    %% ============================================================
    subgraph DRIVER["DRIVER · main.c"]
        M1["1. init state (lokal, no global)<br/>userHead = NULL<br/>laguHead = NULL<br/>genreHead = NULL<br/>penyanyiHead = NULL<br/>katalogRoot = NULL"]
        M2["2. user pilih menu<br/>(add / display / algo / exit)"]
        M3["3. panggil fungsi<br/>sesuai menu"]
        M4["4. loop menu"]
        M1 --> M2 --> M3 --> M4 --> M2
    end

    %% ============================================================
    %% STRUKTUR DATA
    %% ============================================================
    subgraph DATA["STRUKTUR DATA (7 struct)"]
        direction TB

        subgraph D_PARENT["PARENT · UserData · doubly"]
            UD["UserData<br/>─────────────<br/>userId : int<br/>username : char[50]<br/>pass : char[50]<br/>nama : char[100]<br/>tipeAkun : char[20]<br/>userFavAdd : UserFav*<br/>nextUser : UserData*<br/>prevUser : UserData*"]
        end

        subgraph D_RELASI["RELASI · UserFav · doubly"]
            UF["UserFav<br/>─────────────<br/>laguAdd : Lagu*<br/>next : UserFav*<br/>prev : UserFav*"]
        end

        subgraph D_CHILD["CHILD · Lagu · singly"]
            LG["Lagu<br/>─────────────<br/>idLagu : int<br/>judul : char[100]<br/>penyanyi : char[100]<br/>genre : char[100]<br/>durasi : int<br/>star : int<br/>nextLagu : Lagu*<br/>nodeRating : BSTNode*"]
        end

        subgraph D_BST["BST · BSTNode (key = idLagu)"]
            BN["BSTNode<br/>─────────────<br/>idLagu : int (key)<br/>jumlahDiputar : int<br/>lagu : Lagu*<br/>left : BSTNode*<br/>right : BSTNode*"]
        end

        subgraph D_HELPER["HELPER"]
            GR["GenreNode<br/>─────────────<br/>namaGenre : char[50]<br/>LaguAdd : LaguRef*<br/>next : GenreNode*"]
            PY["PenyanyiNode<br/>─────────────<br/>namaPenyanyi : char[100]<br/>laguAdd : LaguRef*<br/>next : PenyanyiNode*"]
            LR["LaguRef<br/>─────────────<br/>lagu : Lagu*<br/>next : LaguRef*"]
        end
    end

    %% ============================================================
    %% FINDER
    %% ============================================================
    subgraph FINDER["FINDER"]
        FD_LAGU["findLagu(laguHead, id)<br/>─────────────<br/>1. p = laguHead<br/>2. while p != NULL<br/>3. if p.id == id: result = p<br/>4. p = p.nextLagu<br/>5. return result"]
        FD_USER["findUser(userHead, uname)<br/>─────────────<br/>1. p = userHead<br/>2. while p != NULL<br/>3. if strcmp(p.username, uname)==0<br/>4. result = p<br/>5. p = p.nextUser<br/>6. return result"]
        FD_GENRE["findGenre(genreHead, nama)<br/>─────────────<br/>traversal list genre<br/>strcmp namaGenre<br/>return node / NULL"]
        FD_PENYANYI["findPenyanyi(penyanyiHead, nama)<br/>─────────────<br/>traversal list penyanyi<br/>strcmp namaPenyanyi<br/>return node / NULL"]
        FD_INPLAY["inPlaylist(U, idLagu)<br/>─────────────<br/>1. p = U.userFavAdd<br/>2. while p != NULL<br/>3. if p.laguAdd.idLagu == id<br/>4. return 1<br/>5. p = p.next<br/>6. return 0"]
        FD_BST["bstSearch(root, id)<br/>─────────────<br/>1. if root==NULL: return NULL<br/>2. if root.id == id: return root<br/>3. if id < root.id:<br/>     recurse root.left<br/>4. else: recurse root.right"]
    end

    %% ============================================================
    %% BST OPERATIONS
    %% ============================================================
    subgraph BSTOP["OPERASI BST"]
        BO_INS["bstInsert(root, L)<br/>─────────────<br/>1. if root==NULL:<br/>     create node, count=0<br/>     return node<br/>2. if L.id < root.id:<br/>     root.left = recurse<br/>3. else if L.id > root.id:<br/>     root.right = recurse<br/>4. return root"]
        BO_COLL["collectBST(root, arr, n)<br/>─────────────<br/>inorder traversal<br/>root -> left -> arr[*n++]<br/>-> right -> fill array"]
        BO_INORD["bstInorder(root)<br/>─────────────<br/>inorder traversal<br/>print [id] judul - putar"]
    end

    %% ============================================================
    %% CREATE FUNCTIONS
    %% ============================================================
    subgraph CREATE["CREATE (alokasi)"]
        C_LAGU["createLagu(id, judul, penyanyi,<br/>genre, durasi)<br/>─────────────<br/>1. malloc Lagu<br/>2. isi semua field<br/>3. jumlahDiputar = 0<br/>4. star = 0<br/>5. nextLagu = NULL<br/>6. nodeRating = NULL<br/>7. return L"]
        C_USER["createUser(id, username, pass,<br/>nama, tipe)<br/>─────────────<br/>1. malloc UserData<br/>2. isi semua field<br/>3. userFavAdd = NULL<br/>4. nextUser = prevUser = NULL<br/>5. return U"]
    end

    %% ============================================================
    %% ADD FUNCTIONS
    %% ============================================================
    subgraph ADD["ADD (insert ke list)"]
        A_LAGU["addLagu(&laguHead, &katalogRoot,<br/>&genreHead, &penyanyiHead, newLagu)<br/>─────────────<br/>1. append ke laguHead (last)<br/>2. katalogRoot = bstInsert(...)<br/>3. g = addGenre(genre)<br/>4. addLaguRef(&g.LaguAdd, L)<br/>5. p = addPenyanyi(penyanyi)<br/>6. addLaguRef(&p.laguAdd, L)<br/>7. L.nodeRating = BST node"]
        A_USER["addUser(&userHead, newUser)<br/>─────────────<br/>1. if userHead==NULL: head = U<br/>2. else: traversal ke last<br/>3. last.nextUser = U<br/>4. U.prevUser = last"]
        A_FAV["addToFav(U, L)<br/>─────────────<br/>1. if inPlaylist(U, L.id): abort<br/>2. malloc UserFav<br/>3. if U.userFavAdd==NULL:<br/>     U.userFavAdd = new<br/>4. else: append to last (doubly)<br/>5. L.star++"]
        A_REMF["removeFromFav(U, idLagu)<br/>─────────────<br/>1. cari node dengan laguAdd.id==id<br/>2. if head: update head<br/>3. else: relink prev/next<br/>4. free node<br/>5. L.star--"]
        A_GENRE["addGenre(&genreHead, nama)<br/>─────────────<br/>1. if findGenre found: return<br/>2. malloc GenreNode<br/>3. insert FIRST (at head)<br/>4. return newGenre"]
        A_PENY["addPenyanyi(&penyanyiHead, nama)<br/>─────────────<br/>1. if findPenyanyi found: return<br/>2. malloc PenyanyiNode<br/>3. insert FIRST (at head)<br/>4. return newPenyanyi"]
        A_REF["addLaguRef(&head, L)<br/>─────────────<br/>1. malloc LaguRef<br/>2. ref.lagu = L<br/>3. ref.next = *head<br/>4. *head = ref"]
    end

    %% ============================================================
    %% ALGO · AKSES PEMUTARAN (ZOOM IN)
    %% ============================================================
    subgraph PLAY["AKSES PEMUTARAN · playLagu"]
        P1["1. input idLagu dari user"]
        P2["2. b = bstSearch(katalogRoot, id)"]
        P3{"3. b == NULL?"}
        P4["4a. print 'tidak ditemukan'<br/>state tetap"]
        P5["4b. b.jumlahDiputar++"]
        P6["4c. b.lagu.nodeRating<br/>.jumlahDiputar++ (sinkron)"]
        P7["4d. print judul + penyanyi<br/>+ jumlahDiputar"]
        P1 --> P2 --> P3
        P3 -->|ya| P4
        P3 -->|tidak| P5 --> P6 --> P7
    end

    %% ============================================================
    %% ALGO · WAJIB
    %% ============================================================
    subgraph WAJIB["ALGO · WAJIB"]
        W2["tampilPalingBanyakDisimpan<br/>─────────────<br/>1. p = laguHead, best = NULL<br/>2. while p: if !best or p.star > best.star<br/>3. best = p<br/>4. p = p.nextLagu<br/>5. if best.star > 0: print best"]
        W3["rekomendasi(laguHead, genreHead, U)<br/>─────────────<br/>1. if U.userFavAdd NULL: abort<br/>2. traversal playlist, cari fav<br/>   (star tertinggi)<br/>3. g = fav.genre<br/>4. findGenre(g)<br/>5. traversal genre.LaguAdd<br/>6. for each LaguRef:<br/>     if !inPlaylist(U, L.id): print"]
        W4["totalDurasiPlaylist(U)<br/>─────────────<br/>1. total = 0<br/>2. p = U.userFavAdd<br/>3. while p: total += p.laguAdd.durasi<br/>4. p = p.next<br/>5. return total"]
    end

    %% ============================================================
    %% ALGO · OPSIONAL
    %% ============================================================
    subgraph OPSIONAL["ALGO · OPSIONAL"]
        O1["shufflePlaylist(U)<br/>─────────────<br/>1. hitung n = panjang playlist<br/>2. if n < 2: return<br/>3. salin node ke array arr[n]<br/>4. Fisher-Yates:<br/>   for i=n-1 downto 1:<br/>     j = rand % (i+1)<br/>     swap arr[i], arr[j]<br/>5. print urutan baru<br/>(data asli tetap)"]
        O2["tampilTrending5(root, laguHead)<br/>─────────────<br/>1. hitung n = total lagu<br/>2. malloc arr[n]<br/>3. collectBST(root, arr, &n)<br/>4. qsort arr by jumlahDiputar DESC<br/>5. print 5 elemen teratas"]
        O3["tampilLaguSama(A, B)<br/>─────────────<br/>1. p = A.userFavAdd<br/>2. while p:<br/>3. if inPlaylist(B, p.laguAdd.id)<br/>4. print lagu<br/>5. p = p.next"]
    end

    %% ============================================================
    %% ALGO · PENGEMBANGAN
    %% ============================================================
    subgraph KEMBANG["ALGO · PENGEMBANGAN"]
        P1A["countIntersection(A, B)<br/>─────────────<br/>1. c = 0; p = A.userFavAdd<br/>2. while p:<br/>3. if inPlaylist(B, p.laguAdd.id): c++<br/>4. p = p.next<br/>5. return c"]
        P2A["getGenreDominan(U, out)<br/>─────────────<br/>1. maxCnt = 0; out = ''<br/>2. for each L in playlist:<br/>3.   hitung cnt = # { L' | genre sama }<br/>4.   if cnt > maxCnt:<br/>5.     out = L.genre; maxCnt = cnt"]
        P3A["getPenyanyiDominan(U, out)<br/>─────────────<br/>sama seperti genreDominan<br/>tapi field = penyanyi"]
        P4A["getTopUsers(userHead, active,<br/>top[], &nTop, maxN)<br/>─────────────<br/>1. buffer UserSim[256]<br/>2. untuk tiap user != active:<br/>3.   hitung irisan playlist<br/>4.   if irisan > 0: buffer += u<br/>5. sort buffer by irisan DESC<br/>6. salin top maxN ke top[]"]
        P5A["countSavedByTop(L, top[], nTop)<br/>─────────────<br/>1. c = 0<br/>2. for i = 0 to nTop-1:<br/>3.   if inPlaylist(top[i], L.id): c++<br/>4. return c"]
        P6A["rekomendasiBerbobot(laguHead,<br/>userHead, U)<br/>─────────────<br/>1. if playlist U kosong: return<br/>2. getGenreDominan(U, gDom)<br/>3. getPenyanyiDominan(U, pDom)<br/>4. getTopUsers(userHead, U, top10)<br/>5. for each L in laguHead:<br/>   - if inPlaylist(U, L.id): skip<br/>   - gm = L.genre == gDom ? 1 : 0<br/>   - pm = L.penyanyi == pDom ? 1 : 0<br/>   - ir = countSavedByTop(L, top10)<br/>   - if ir >= 1:<br/>       skor = 3*gm + 2*pm + (L.star+5)*(ir/10)<br/>       simpan ke cand[]<br/>6. sort cand by skor DESC<br/>7. print top-10 + detail"]
    end

    %% ============================================================
    %% DISPLAY
    %% ============================================================
    subgraph DISPLAY["DISPLAY"]
        D1["tampilLaguAll(laguHead)<br/>─────────────<br/>traversal list Lagu<br/>print [id] judul - penyanyi<br/>genre · durasi · star · putar"]
        D2["tampilGenre(genreHead)<br/>─────────────<br/>traversal GenreNode<br/>hitung lagu via LaguRef<br/>print namaGenre + count"]
        D3["tampilPenyanyi(penyanyiHead)<br/>─────────────<br/>traversal PenyanyiNode<br/>hitung lagu via LaguRef<br/>print namaPenyanyi + count"]
        D4["tampilLaguByGenre(genreHead,<br/>namaGenre)<br/>─────────────<br/>1. g = findGenre(genreHead, nama)<br/>2. if g==NULL: print tidak ada<br/>3. traversal g.LaguAdd (LaguRef)<br/>4. print tiap lagu"]
        D5["tampilLaguByPenyanyi(penyanyiHead,<br/>nama)<br/>─────────────<br/>1. p = findPenyanyi(penyanyiHead, nama)<br/>2. if p==NULL: print tidak ada<br/>3. traversal p.laguAdd (LaguRef)<br/>4. print tiap lagu"]
        D6["tampilPlaylistUser(U)<br/>─────────────<br/>1. if U.userFavAdd NULL: print (kosong)<br/>2. p = U.userFavAdd<br/>3. while p: print nomor. judul - penyanyi<br/>4. print total durasi via totalDurasiPlaylist"]
    end

    %% ============================================================
    %% CROSS-EDGES · DRIVER -> SEMUA
    %% ============================================================
    M3 ==>|add lagu| A_LAGU
    M3 ==>|add user| A_USER
    M3 ==>|simpan ke fav| A_FAV
    M3 ==>|putar| P1
    M3 ==>|tampil| D1
    M3 ==>|tampil playlist| D6
    M3 ==>|algo| W2

    %% ============================================================
    %% CROSS-EDGES · ADD -> CREATE
    %% ============================================================
    A_LAGU ==>|buat node| C_LAGU
    A_USER ==>|buat node| C_USER

    %% ============================================================
    %% CROSS-EDGES · ADD -> DATA
    %% ============================================================
    A_LAGU ==>|append last| LG
    A_LAGU ==>|insert BST| BN
    A_LAGU ==>|insert first| GR
    A_LAGU ==>|insert first| PY
    A_LAGU ==>|add ref| LR
    A_LAGU -.via.-> BO_INS

    A_USER ==>|append last| UD

    A_FAV ==>|append last| UF
    A_FAV ==>|star++| LG
    A_FAV -.cek dulu.-> FD_INPLAY

    A_REMF ==>|delete| UF
    A_REMF ==>|star--| LG

    A_GENRE ==>|insert first| GR
    A_PENY ==>|insert first| PY
    A_REF ==>|insert first| LR

    %% ============================================================
    %% CROSS-EDGES · FINDER -> DATA
    %% ============================================================
    FD_LAGU -.traverse.-> LG
    FD_USER -.traverse.-> UD
    FD_GENRE -.traverse.-> GR
    FD_PENYANYI -.traverse.-> PY
    FD_INPLAY -.traverse.-> UF
    FD_BST -.traverse.-> BN

    %% ============================================================
    %% CROSS-EDGES · BST -> DATA
    %% ============================================================
    BO_INS ==>|insert| BN
    BO_COLL ==>|collect| BN
    BO_INORD ==>|print| BN

    %% ============================================================
    %% CROSS-EDGES · PLAYBACK -> DATA
    %% ============================================================
    P2 -.panggil.-> FD_BST
    P5 ==>|update count| BN
    P6 ==>|sinkron| LG
    LG -.nodeRating.-> BN

    %% ============================================================
    %% CROSS-EDGES · WAJIB -> DATA
    %% ============================================================
    W2 ==>|scan star| LG
    W3 ==>|cari fav| UF
    W3 -.cari genre.-> FD_GENRE
    W3 -.cek duplikat.-> FD_INPLAY
    W3 ==>|scan LaguRef| LR
    W4 ==>|sum durasi| UF

    %% ============================================================
    %% CROSS-EDGES · OPSIONAL -> DATA
    %% ============================================================
    O1 ==>|salin node| UF
    O2 -.panggil.-> BO_COLL
    O2 ==>|sort & top5| BN
    O3 ==>|irisan| UF
    O3 -.cek.-> FD_INPLAY

    %% ============================================================
    %% CROSS-EDGES · PENGEMBANGAN -> DATA
    %% ============================================================
    P1A ==>|irisan| UF
    P2A ==>|hitung genre| UF
    P3A ==>|hitung penyanyi| UF
    P4A ==>|scan user| UD
    P4A -.panggil.-> P1A
    P5A ==>|cek topN| UF
    P5A -.panggil.-> FD_INPLAY
    P6A ==>|skor| LG
    P6A -.panggil.-> P2A
    P6A -.panggil.-> P3A
    P6A -.panggil.-> P4A
    P6A -.panggil.-> P5A
    P6A -.cek duplikat.-> FD_INPLAY

    %% ============================================================
    %% CROSS-EDGES · DISPLAY -> DATA
    %% ============================================================
    D1 ==>|scan| LG
    D2 ==>|scan| GR
    D2 ==>|via ref| LR
    D3 ==>|scan| PY
    D3 ==>|via ref| LR
    D4 -.panggil.-> FD_GENRE
    D4 ==>|scan ref| LR
    D5 -.panggil.-> FD_PENYANYI
    D5 ==>|scan ref| LR
    D6 ==>|scan| UF
    D6 -.panggil.-> W4

    %% ============================================================
    %% POINTER STRUCTURAL (data -> data)
    %% ============================================================
    UD -.userFavAdd.-> UF
    UF -.laguAdd.-> LG
    LG -.nodeRating.-> BN
    GR -.LaguAdd.-> LR
    PY -.laguAdd.-> LR
    LR -.lagu.-> LG

    %% ============================================================
    %% STYLING
    %% ============================================================
    classDef drv      fill:#eceff1,stroke:#37474f,stroke-width:2px;
    classDef parent   fill:#e3f2fd,stroke:#1565c0,stroke-width:2px;
    classDef relasi   fill:#fff3e0,stroke:#ef6c00,stroke-width:2px;
    classDef child    fill:#e8f5e9,stroke:#2e7d32,stroke-width:2px;
    classDef bst      fill:#f3e5f5,stroke:#6a1b9a,stroke-width:2px;
    classDef helper   fill:#fce4ec,stroke:#c2185b,stroke-width:2px;
    classDef finder   fill:#e8eaf6,stroke:#283593,stroke-width:2px;
    classDef create   fill:#f5f5f5,stroke:#616161,stroke-width:2px;
    classDef add      fill:#fff8e1,stroke:#f57f17,stroke-width:2px;
    classDef play     fill:#ffebee,stroke:#c62828,stroke-width:3px;
    classDef wajib    fill:#ffcdd2,stroke:#b71c1c,stroke-width:2px;
    classDef opsional fill:#e0f7fa,stroke:#00838f,stroke-width:2px;
    classDef kembang  fill:#fff9c4,stroke:#f9a825,stroke-width:2px;
    classDef display  fill:#f1f8e9,stroke:#558b2f,stroke-width:2px;
    classDef bstop    fill:#ede7f6,stroke:#4527a0,stroke-width:2px;

    class M1,M2,M3,M4 drv;
    class UD parent;
    class UF relasi;
    class LG child;
    class BN bst;
    class GR,PY,LR helper;
    class FD_LAGU,FD_USER,FD_GENRE,FD_PENYANYI,FD_INPLAY,FD_BST finder;
    class C_LAGU,C_USER create;
    class A_LAGU,A_USER,A_FAV,A_REMF,A_GENRE,A_PENY,A_REF add;
    class P1,P2,P3,P4,P5,P6,P7 play;
    class W2,W3,W4 wajib;
    class O1,O2,O3 opsional;
    class P1A,P2A,P3A,P4A,P5A,P6A kembang;
    class D1,D2,D3,D4,D5,D6 display;
    class BO_INS,BO_COLL,BO_INORD bstop;
```

---

## Cara Baca Diagram

| Warna / Bentuk | Arti |
|---|---|
| Abu-abu | Driver `main.c` (owner semua list head) |
| Biru | Parent (`UserData`) |
| Oranye | Relasi (`UserFav`) |
| Hijau | Child (`Lagu`) |
| Ungu | BST (`BSTNode`) |
| Pink | Helper (`GenreNode`, `PenyanyiNode`, `LaguRef`) |
| Biru indigo | Finder (`find*`, `bstSearch`) |
| Merah terang | **Akses pemutaran** (`playLagu` 7 langkah) |
| Merah muda | Algo WAJIB |
| Cyan | Algo OPSIONAL |
| Kuning | Algo PENGEMBANGAN |
| Hijau muda | Display |
| `-->` | Pointer struktural data |
| `-.->` | Pointer referensi / lookup |
| `==>` | Algo akses / mutasi data |

---

## Fungsionalitas

### Wajib
1. `playLagu` — putar lagu, update `jumlahDiputar` di BST (sinkron ke Lagu)
2. `tampilPalingBanyakDisimpan` — lagu dengan `star` tertinggi
3. `rekomendasi` — lagu bergenre sama dengan favorit user, belum disave
4. `totalDurasiPlaylist` — total durasi playlist user

### Opsional
1. `shufflePlaylist` — mode acak
2. `tampilTrending5` — 5 lagu trending berdasarkan `jumlahDiputar`
3. `tampilLaguSama` — irisan playlist 2 user

### Pengembangan
1. `rekomendasiBerbobot` — skor = `3·gM + 2·pM + (star+5)·(irisanTop10/10)`

---

## Kepatuhan Rule TUBES

| Rule | Status |
|---|---|
| (a) ADT List tidak dimodif | User = doubly, Lagu = singly |
| (b) Modif pointer elemen | `nodeRating`, `laguAdd`, `LaguAdd` |
| (c) Insert berbeda per list | User/Lagu/UserFav = last; Genre/Penyanyi/LaguRef = first |
| (d) Delete sesuai kebutuhan | `removeFromFav` (delete first) |
| (e) Multi-file | `adt.h`, `list_user.c`, `list_lagu.c`, `list_relasi.c`, `bst.c`, `fitur.c`, `main.c` |
| (f) No break/return in loop; lib terbatas | Flag boolean; lib: `stdio, stdlib, string, stdbool` |
| (g) Parameter, no global | Semua list head di `main()`, diteruskan via parameter |
| (h) IS/FS di semua subprogram | Ada di `adt.h` |