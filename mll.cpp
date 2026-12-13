#include <iostream>
#include <iomanip>
#include "mll.h"
using namespace std;

void createListPengguna(ListPengguna &LP) {
    LP.first = NULL;
}

adrPengguna createElmPengguna(InfoPengguna x) {
    adrPengguna P = new ElmPengguna;
    P->info = x;
    P->next = NULL;
    return P;
}

bool insertLastPengguna(ListPengguna &LP, adrPengguna P) {
    if (findPengguna(LP, P->info.idPengguna) != NULL) {
        return false;
    }
    if (LP.first == NULL) {
        LP.first = P;
    } else {
        adrPengguna Q = LP.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = P;
    }
    return true;
}

bool deletePengguna(ListPengguna &LP, ListRelasi &LR, string idPengguna) {
    adrPengguna P = LP.first;
    adrPengguna prec = NULL;
    while (P != NULL && P->info.idPengguna != idPengguna) {
        prec = P;
        P = P->next;
    }
    if (P == NULL) {
        return false;
    }
    hapusRelasiPengguna(LR, P);
    if (prec == NULL) {
        LP.first = P->next;
    } else {
        prec->next = P->next;
    }
    delete P;
    return true;
}

adrPengguna findPengguna(ListPengguna LP, string idPengguna) {
    adrPengguna P = LP.first;
    while (P != NULL) {
        if (P->info.idPengguna == idPengguna) {
            return P;
        }
        P = P->next;
    }
    return NULL;
}

void showAllPengguna(ListPengguna LP) {
    if (LP.first == NULL) {
        cout << "  (List pengguna kosong)" << endl;
        return;
    }
    cout << left << setw(5) << "No" << setw(8) << "ID" << setw(16) << "Nama"
         << setw(14) << "Target/Minggu" << endl;
    cout << string(43, '-') << endl;
    int no = 1;
    adrPengguna P = LP.first;
    while (P != NULL) {
        cout << left << setw(5) << no << setw(8) << P->info.idPengguna
             << setw(16) << P->info.nama << setw(14) << P->info.targetMingguan << endl;
        no++;
        P = P->next;
    }
}

void createListAnime(ListAnime &LA) {
    LA.first = NULL;
}

adrAnime createElmAnime(InfoAnime x) {
    adrAnime A = new ElmAnime;
    A->info = x;
    A->next = NULL;
    return A;
}

bool insertLastAnime(ListAnime &LA, adrAnime A) {
    if (findAnime(LA, A->info.kodeAnime) != NULL) {
        return false;
    }
    if (LA.first == NULL) {
        LA.first = A;
    } else {
        adrAnime Q = LA.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = A;
    }
    return true;
}

bool deleteAnime(ListAnime &LA, ListRelasi &LR, string kodeAnime) {
    adrAnime A = LA.first;
    adrAnime prec = NULL;
    while (A != NULL && A->info.kodeAnime != kodeAnime) {
        prec = A;
        A = A->next;
    }
    if (A == NULL) {
        return false;
    }
    hapusRelasiAnime(LR, A);
    if (prec == NULL) {
        LA.first = A->next;
    } else {
        prec->next = A->next;
    }
    delete A;
    return true;
}

adrAnime findAnime(ListAnime LA, string kodeAnime) {
    adrAnime A = LA.first;
    while (A != NULL) {
        if (A->info.kodeAnime == kodeAnime) {
            return A;
        }
        A = A->next;
    }
    return NULL;
}

void showAllAnime(ListAnime LA) {
    if (LA.first == NULL) {
        cout << "  (List anime kosong)" << endl;
        return;
    }
    cout << left << setw(5) << "No" << setw(8) << "Kode" << setw(34) << "Judul"
         << setw(12) << "Studio" << setw(8) << "Episode" << endl;
    cout << string(67, '-') << endl;
    int no = 1;
    adrAnime A = LA.first;
    while (A != NULL) {
        cout << left << setw(5) << no << setw(8) << A->info.kodeAnime
             << setw(34) << A->info.judul << setw(12) << A->info.studio
             << setw(8) << A->info.jumlahEpisode << endl;
        no++;
        A = A->next;
    }
}

void createListRelasi(ListRelasi &LR) {
    LR.first = NULL;
}

void hapusRelasiPengguna(ListRelasi &LR, adrPengguna P) {
    adrRelasi R = LR.first;
    adrRelasi prec = NULL;
    while (R != NULL) {
        if (R->parent == P) {
            adrRelasi hapus = R;
            R = R->next;
            if (prec == NULL) {
                LR.first = R;
            } else {
                prec->next = R;
            }
            delete hapus;
        } else {
            prec = R;
            R = R->next;
        }
    }
}

void hapusRelasiAnime(ListRelasi &LR, adrAnime A) {
    adrRelasi R = LR.first;
    adrRelasi prec = NULL;
    while (R != NULL) {
        if (R->child == A) {
            adrRelasi hapus = R;
            R = R->next;
            if (prec == NULL) {
                LR.first = R;
            } else {
                prec->next = R;
            }
            delete hapus;
        } else {
            prec = R;
            R = R->next;
        }
    }
}

adrRelasi createElmRelasi(InfoRelasi x, adrPengguna P, adrAnime A) {
    adrRelasi R = new ElmRelasi;
    R->info = x;
    R->parent = P;
    R->child = A;
    R->next = NULL;
    return R;
}

adrRelasi findRelasi(ListRelasi LR, adrPengguna P, adrAnime A) {
    adrRelasi R = LR.first;
    while (R != NULL) {
        if (R->parent == P && R->child == A) {
            return R;
        }
        R = R->next;
    }
    return NULL;
}

int insertLastRelasi(ListRelasi &LR, ListPengguna LP, ListAnime LA,
                     string idPengguna, string kodeAnime, InfoRelasi x) {
    adrPengguna P = findPengguna(LP, idPengguna);
    if (P == NULL) {
        return 1;
    }
    adrAnime A = findAnime(LA, kodeAnime);
    if (A == NULL) {
        return 2;
    }
    if (findRelasi(LR, P, A) != NULL) {
        return 3;
    }
    if (x.episodeTerakhir > A->info.jumlahEpisode) {
        return 4;
    }
    bool statusValid = (x.status == "Menonton" || x.status == "Selesai" ||
                        x.status == "Dijeda" || x.status == "Rencana");
    if (!statusValid || x.skor < 0 || x.skor > 10 || x.episodeTerakhir < 0) {
        return 5;
    }
    adrRelasi R = createElmRelasi(x, P, A);
    if (LR.first == NULL) {
        LR.first = R;
    } else {
        adrRelasi Q = LR.first;
        while (Q->next != NULL) {
            Q = Q->next;
        }
        Q->next = R;
    }
    return 0;
}

bool deleteRelasi(ListRelasi &LR, adrPengguna P, adrAnime A) {
    adrRelasi R = LR.first;
    adrRelasi prec = NULL;
    while (R != NULL && !(R->parent == P && R->child == A)) {
        prec = R;
        R = R->next;
    }
    if (R == NULL) {
        return false;
    }
    if (prec == NULL) {
        LR.first = R->next;
    } else {
        prec->next = R->next;
    }
    delete R;
    return true;
}

void showAnimeDariPengguna(ListRelasi LR, adrPengguna P) {
    cout << "Anime yang dilacak " << P->info.nama << " (" << P->info.idPengguna
         << "):" << endl;
    bool ada = false;
    int no = 1;
    adrRelasi R = LR.first;
    while (R != NULL) {
        if (R->parent == P) {
            if (!ada) {
                cout << left << setw(5) << "No" << setw(8) << "Kode" << setw(34)
                     << "Judul" << setw(10) << "Episode" << setw(12) << "Status"
                     << setw(5) << "Skor" << endl;
                cout << string(74, '-') << endl;
                ada = true;
            }
            cout << left << setw(5) << no << setw(8) << R->child->info.kodeAnime
                 << setw(34) << R->child->info.judul
                 << setw(10) << R->info.episodeTerakhir
                 << setw(12) << R->info.status << setw(5) << R->info.skor << endl;
            no++;
        }
        R = R->next;
    }
    if (!ada) {
        cout << "  (Pengguna ini belum melacak anime apa pun)" << endl;
    }
}

void showPenggunaDariAnime(ListRelasi LR, adrAnime A) {
    cout << "Pengguna yang melacak " << A->info.judul << " ("
         << A->info.kodeAnime << "):" << endl;
    bool ada = false;
    int no = 1;
    adrRelasi R = LR.first;
    while (R != NULL) {
        if (R->child == A) {
            if (!ada) {
                cout << left << setw(5) << "No" << setw(8) << "ID" << setw(16)
                     << "Nama" << setw(10) << "Episode" << setw(12) << "Status"
                     << setw(5) << "Skor" << endl;
                cout << string(56, '-') << endl;
                ada = true;
            }
            cout << left << setw(5) << no << setw(8) << R->parent->info.idPengguna
                 << setw(16) << R->parent->info.nama
                 << setw(10) << R->info.episodeTerakhir
                 << setw(12) << R->info.status << setw(5) << R->info.skor << endl;
            no++;
        }
        R = R->next;
    }
    if (!ada) {
        cout << "  (Anime ini belum dilacak oleh siapa pun)" << endl;
    }
}

int countPenggunaDariAnime(ListRelasi LR, adrAnime A) {
    int jumlah = 0;
    adrRelasi R = LR.first;
    while (R != NULL) {
        if (R->child == A) {
            jumlah++;
        }
        R = R->next;
    }
    return jumlah;
}

int countAnimeTanpaPengguna(ListAnime LA, ListRelasi LR) {
    int jumlah = 0;
    adrAnime A = LA.first;
    while (A != NULL) {
        if (countPenggunaDariAnime(LR, A) == 0) {
            jumlah++;
        }
        A = A->next;
    }
    return jumlah;
}

int countPenggunaTanpaAnime(ListPengguna LP, ListRelasi LR) {
    int jumlah = 0;
    adrPengguna P = LP.first;
    while (P != NULL) {
        bool punya = false;
        adrRelasi R = LR.first;
        while (R != NULL && !punya) {
            if (R->parent == P) {
                punya = true;
            }
            R = R->next;
        }
        if (!punya) {
            jumlah++;
        }
        P = P->next;
    }
    return jumlah;
}
