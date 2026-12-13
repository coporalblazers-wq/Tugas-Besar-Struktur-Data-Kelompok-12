#include <iostream>
#include <limits>
#include "mll.h"
using namespace std;

void isiDataAwal(ListPengguna &LP, ListAnime &LA, ListRelasi &LR) {
    InfoPengguna u[4] = {
        {"U01", "Raka", 7},
        {"U02", "Sinta", 5},
        {"U03", "Dimas", 3},
        {"U04", "Nadia", 10}
    };
    for (int i = 0; i < 4; i++) {
        insertLastPengguna(LP, createElmPengguna(u[i]));
    }
    InfoAnime a[5] = {
        {"A01", "Sousou no Frieren", "Madhouse", 28},
        {"A02", "Jujutsu Kaisen", "MAPPA", 24},
        {"A03", "Kimetsu no Yaiba", "Ufotable", 26},
        {"A04", "Shingeki no Kyojin", "Wit Studio", 25},
        {"A05", "Fullmetal Alchemist: Brotherhood", "Bones", 64}
    };
    for (int i = 0; i < 5; i++) {
        insertLastAnime(LA, createElmAnime(a[i]));
    }
    insertLastRelasi(LR, LP, LA, "U01", "A01", {28, "Selesai", 10});
    insertLastRelasi(LR, LP, LA, "U01", "A02", {12, "Menonton", 8});
    insertLastRelasi(LR, LP, LA, "U02", "A01", {15, "Menonton", 9});
    insertLastRelasi(LR, LP, LA, "U02", "A03", {26, "Selesai", 9});
    insertLastRelasi(LR, LP, LA, "U03", "A02", {24, "Selesai", 9});
    insertLastRelasi(LR, LP, LA, "U03", "A04", {8, "Dijeda", 7});
}

string bacaTeks(const string &label) {
    string s;
    cout << label;
    getline(cin, s);
    return s;
}

int bacaInt(const string &label, int minimal) {
    int x;
    cout << label;
    while (true) {
        if (cin >> x) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            if (x >= minimal) {
                return x;
            }
            cout << "Nilai minimal " << minimal << ". Ulangi: ";
        } else {
            if (cin.eof()) {
                return minimal;
            }
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Input harus angka. Ulangi: ";
        }
    }
}

string pilihStatus() {
    cout << "Status: 1. Menonton  2. Selesai  3. Dijeda  4. Rencana" << endl;
    int s = bacaInt("Pilih status (1-4): ", 1);
    while (s > 4) {
        s = bacaInt("Harus 1-4. Ulangi: ", 1);
    }
    if (s == 1) return "Menonton";
    if (s == 2) return "Selesai";
    if (s == 3) return "Dijeda";
    return "Rencana";
}

void menuPengguna(ListPengguna &LP, ListRelasi &LR) {
    int p;
    do {
        cout << "\n=== KELOLA LIST PARENT (PENGGUNA) ===" << endl;
        cout << "1. Insert pengguna\n2. Delete pengguna\n3. Find pengguna\n"
             << "4. Show all pengguna\n0. Kembali" << endl;
        p = bacaInt("Pilih: ", 0);
        if (p == 1) {
            InfoPengguna x;
            x.idPengguna = bacaTeks("ID pengguna       : ");
            if (x.idPengguna.empty()) {
                cout << "Gagal: ID tidak boleh kosong." << endl;
                continue;
            }
            x.nama = bacaTeks("Nama pengguna     : ");
            x.targetMingguan = bacaInt("Target eps/minggu  : ", 0);
            adrPengguna P = createElmPengguna(x);
            if (insertLastPengguna(LP, P)) {
                cout << "Pengguna berhasil ditambahkan." << endl;
            } else {
                delete P;
                cout << "Gagal: ID pengguna sudah ada." << endl;
            }
        } else if (p == 2) {
            string id = bacaTeks("ID pengguna yang dihapus: ");
            if (deletePengguna(LP, LR, id)) {
                cout << "Pengguna beserta seluruh relasinya berhasil dihapus." << endl;
            } else {
                cout << "ID pengguna tidak ditemukan." << endl;
            }
        } else if (p == 3) {
            string id = bacaTeks("ID pengguna yang dicari: ");
            adrPengguna P = findPengguna(LP, id);
            if (P != NULL) {
                cout << "Ditemukan: " << P->info.nama << " | Target "
                     << P->info.targetMingguan << " episode/minggu" << endl;
            } else {
                cout << "ID pengguna tidak ditemukan." << endl;
            }
        } else if (p == 4) {
            showAllPengguna(LP);
        }
    } while (p != 0);
}

void menuAnime(ListAnime &LA, ListRelasi &LR) {
    int p;
    do {
        cout << "\n=== KELOLA LIST CHILD (ANIME) ===" << endl;
        cout << "1. Insert anime\n2. Delete anime\n3. Find anime\n"
             << "4. Show all anime\n0. Kembali" << endl;
        p = bacaInt("Pilih: ", 0);
        if (p == 1) {
            InfoAnime x;
            x.kodeAnime = bacaTeks("Kode anime     : ");
            if (x.kodeAnime.empty()) {
                cout << "Gagal: kode tidak boleh kosong." << endl;
                continue;
            }
            x.judul = bacaTeks("Judul anime    : ");
            x.studio = bacaTeks("Studio         : ");
            x.jumlahEpisode = bacaInt("Jumlah episode : ", 1);
            adrAnime A = createElmAnime(x);
            if (insertLastAnime(LA, A)) {
                cout << "Anime berhasil ditambahkan." << endl;
            } else {
                delete A;
                cout << "Gagal: kode anime sudah ada." << endl;
            }
        } else if (p == 2) {
            string kode = bacaTeks("Kode anime yang dihapus: ");
            if (deleteAnime(LA, LR, kode)) {
                cout << "Anime beserta seluruh relasinya berhasil dihapus." << endl;
            } else {
                cout << "Kode anime tidak ditemukan." << endl;
            }
        } else if (p == 3) {
            string kode = bacaTeks("Kode anime yang dicari: ");
            adrAnime A = findAnime(LA, kode);
            if (A != NULL) {
                cout << "Ditemukan: " << A->info.judul << " | " << A->info.studio
                     << " | " << A->info.jumlahEpisode << " episode" << endl;
            } else {
                cout << "Kode anime tidak ditemukan." << endl;
            }
        } else if (p == 4) {
            showAllAnime(LA);
        }
    } while (p != 0);
}

void menuRelasi(ListPengguna &LP, ListAnime &LA, ListRelasi &LR) {
    int p;
    do {
        cout << "\n=== KELOLA LIST RELASI (TONTONAN) ===" << endl;
        cout << "1. Insert relasi (hubungkan pengguna - anime)\n"
             << "2. Delete relasi\n"
             << "3. Find relasi pengguna - anime\n"
             << "4. Show anime dari pengguna tertentu\n"
             << "5. Show pengguna dari anime tertentu\n"
             << "6. Count pengguna yang melacak anime tertentu\n"
             << "7. Count anime tanpa pengguna\n"
             << "8. Count pengguna tanpa anime\n"
             << "0. Kembali" << endl;
        p = bacaInt("Pilih: ", 0);

        if (p == 1) {
            string id = bacaTeks("ID pengguna       : ");
            string kode = bacaTeks("Kode anime        : ");
            InfoRelasi x;
            x.episodeTerakhir = bacaInt("Episode terakhir  : ", 0);
            x.status = pilihStatus();
            x.skor = bacaInt("Skor (0-10)       : ", 0);
            int hasil = insertLastRelasi(LR, LP, LA, id, kode, x);
            if (hasil == 0) {
                cout << "Relasi berhasil ditambahkan." << endl;
            } else if (hasil == 1) {
                cout << "Gagal: ID pengguna tidak ditemukan." << endl;
            } else if (hasil == 2) {
                cout << "Gagal: kode anime tidak ditemukan." << endl;
            } else if (hasil == 3) {
                cout << "Gagal: pengguna dan anime tersebut sudah berelasi." << endl;
            } else if (hasil == 4) {
                cout << "Gagal: episode terakhir melebihi jumlah episode anime." << endl;
            } else {
                cout << "Gagal: skor harus 0-10 dan episode tidak boleh negatif." << endl;
            }
        } else if (p == 2) {
            string id = bacaTeks("ID pengguna : ");
            string kode = bacaTeks("Kode anime  : ");
            adrPengguna P = findPengguna(LP, id);
            adrAnime A = findAnime(LA, kode);
            if (P == NULL || A == NULL) {
                cout << "Pengguna atau anime tidak ditemukan." << endl;
            } else if (deleteRelasi(LR, P, A)) {
                cout << "Relasi berhasil dihapus (pengguna dan anime tetap ada)." << endl;
            } else {
                cout << "Relasi tidak ditemukan (belum berelasi)." << endl;
            }
        } else if (p == 3) {
            string id = bacaTeks("ID pengguna : ");
            string kode = bacaTeks("Kode anime  : ");
            adrPengguna P = findPengguna(LP, id);
            adrAnime A = findAnime(LA, kode);
            if (P == NULL || A == NULL) {
                cout << "Pengguna atau anime tidak ditemukan." << endl;
            } else {
                adrRelasi R = findRelasi(LR, P, A);
                if (R != NULL) {
                    cout << "Relasi ditemukan: " << P->info.nama << " -> "
                         << A->info.judul << " | episode " << R->info.episodeTerakhir
                         << " | " << R->info.status << " | skor " << R->info.skor << endl;
                } else {
                    cout << "Pengguna dan anime tersebut belum berelasi." << endl;
                }
            }
        } else if (p == 4) {
            string id = bacaTeks("ID pengguna : ");
            adrPengguna P = findPengguna(LP, id);
            if (P == NULL) {
                cout << "ID pengguna tidak ditemukan." << endl;
            } else {
                showAnimeDariPengguna(LR, P);
            }
        } else if (p == 5) {
            string kode = bacaTeks("Kode anime : ");
            adrAnime A = findAnime(LA, kode);
            if (A == NULL) {
                cout << "Kode anime tidak ditemukan." << endl;
            } else {
                showPenggunaDariAnime(LR, A);
            }
        } else if (p == 6) {
            string kode = bacaTeks("Kode anime : ");
            adrAnime A = findAnime(LA, kode);
            if (A == NULL) {
                cout << "Kode anime tidak ditemukan." << endl;
            } else {
                cout << "Jumlah pengguna yang melacak " << A->info.judul << " : "
                     << countPenggunaDariAnime(LR, A) << endl;
            }
        } else if (p == 7) {
            cout << "Jumlah anime yang belum dilacak siapa pun : "
                 << countAnimeTanpaPengguna(LA, LR) << endl;
        } else if (p == 8) {
            cout << "Jumlah pengguna yang belum melacak anime : "
                 << countPenggunaTanpaAnime(LP, LR) << endl;
        }
    } while (p != 0);
}

int main() {
    ListPengguna LP;
    ListAnime LA;
    ListRelasi LR;
    createListPengguna(LP);
    createListAnime(LA);
    createListRelasi(LR);
    isiDataAwal(LP, LA, LR);

    int pilih;
    do {
        cout << "\n===== SISTEM ANIME EPISODE TRACKER (MLL TIPE B) =====" << endl;
        cout << "1. Kelola List Parent (Pengguna)" << endl;
        cout << "2. Kelola List Child (Anime)" << endl;
        cout << "3. Kelola List Relasi (Tontonan)" << endl;
        cout << "0. Keluar" << endl;
        pilih = bacaInt("Pilih: ", 0);
        if (pilih == 1) {
            menuPengguna(LP, LR);
        } else if (pilih == 2) {
            menuAnime(LA, LR);
        } else if (pilih == 3) {
            menuRelasi(LP, LA, LR);
        }
    } while (pilih != 0);

    while (LP.first != NULL) {
        deletePengguna(LP, LR, LP.first->info.idPengguna);
    }
    while (LA.first != NULL) {
        deleteAnime(LA, LR, LA.first->info.kodeAnime);
    }
    cout << "Program selesai." << endl;
    return 0;
}
