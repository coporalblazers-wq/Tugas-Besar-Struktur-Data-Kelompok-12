#ifndef MLL_H_INCLUDED
#define MLL_H_INCLUDED
#include <string>

struct InfoPengguna {
    std::string idPengguna;
    std::string nama;
    int targetMingguan;
};
typedef struct ElmPengguna *adrPengguna;
struct ElmPengguna {
    InfoPengguna info;
    adrPengguna next;
};
struct ListPengguna {
    adrPengguna first;
};

struct InfoAnime {
    std::string kodeAnime;
    std::string judul;
    std::string studio;
    int jumlahEpisode;
};
typedef struct ElmAnime *adrAnime;
struct ElmAnime {
    InfoAnime info;
    adrAnime next;
};
struct ListAnime {
    adrAnime first;
};

struct InfoRelasi {
    int episodeTerakhir;
    std::string status;
    int skor;
};
typedef struct ElmRelasi *adrRelasi;
struct ElmRelasi {
    InfoRelasi info;
    adrPengguna parent;
    adrAnime child;
    adrRelasi next;
};
struct ListRelasi {
    adrRelasi first;
};

void createListPengguna(ListPengguna &LP);
adrPengguna createElmPengguna(InfoPengguna x);
bool insertLastPengguna(ListPengguna &LP, adrPengguna P);
bool deletePengguna(ListPengguna &LP, ListRelasi &LR, std::string idPengguna);
adrPengguna findPengguna(ListPengguna LP, std::string idPengguna);
void showAllPengguna(ListPengguna LP);

void createListAnime(ListAnime &LA);
adrAnime createElmAnime(InfoAnime x);
bool insertLastAnime(ListAnime &LA, adrAnime A);
bool deleteAnime(ListAnime &LA, ListRelasi &LR, std::string kodeAnime);
adrAnime findAnime(ListAnime LA, std::string kodeAnime);
void showAllAnime(ListAnime LA);

void createListRelasi(ListRelasi &LR);
void hapusRelasiPengguna(ListRelasi &LR, adrPengguna P);
void hapusRelasiAnime(ListRelasi &LR, adrAnime A);

adrRelasi createElmRelasi(InfoRelasi x, adrPengguna P, adrAnime A);
adrRelasi findRelasi(ListRelasi LR, adrPengguna P, adrAnime A);
int insertLastRelasi(ListRelasi &LR, ListPengguna LP, ListAnime LA,
                     std::string idPengguna, std::string kodeAnime,
                     InfoRelasi x);
bool deleteRelasi(ListRelasi &LR, adrPengguna P, adrAnime A);
void showAnimeDariPengguna(ListRelasi LR, adrPengguna P);

void showPenggunaDariAnime(ListRelasi LR, adrAnime A);
int countPenggunaDariAnime(ListRelasi LR, adrAnime A);
int countAnimeTanpaPengguna(ListAnime LA, ListRelasi LR);
int countPenggunaTanpaAnime(ListPengguna LP, ListRelasi LR);

#endif
