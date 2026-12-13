#include "../../header/hakim.h"

void deleteFirstHakim(ListHakim &LH, adrHakim &P) {
    if (isEmptyHakim(LH)) {
        P = nullptr;
    } else {
        P = LH.first;
        if (LH.first == LH.last) {
            LH.first = nullptr;
            LH.last = nullptr;
        } else {
            LH.first = LH.first->next;
            P->next = nullptr;
        }
    }
}

void deleteAfterHakim(ListHakim &LH, adrHakim Prec, adrHakim &P) {
    if (isEmptyHakim(LH) || Prec == nullptr || Prec->next == nullptr) {
        P = nullptr;
    } else {
        P = Prec->next;
        Prec->next = P->next;
        if (P == LH.last) {
            LH.last = Prec;
        }
        P->next = nullptr;
    }
}

void deleteLastHakim(ListHakim &LH, adrHakim &P) {
    if (isEmptyHakim(LH)) {
        P = nullptr;
    } else if (LH.first == LH.last) {
        P = LH.first;
        LH.first = nullptr;
        LH.last = nullptr;
    } else {
        // Karena SLL (tanpa prev), cari elemen tepat sebelum last
        adrHakim prevLast = LH.first;
        while (prevLast->next != LH.last) {
            prevLast = prevLast->next;
        }
        P = LH.last;
        LH.last = prevLast;
        LH.last->next = nullptr;
        P->next = nullptr;
    }
}

adrHakim findHakim(ListHakim LH, string id_hakim) {
    adrHakim P = LH.first;
    while (P != nullptr && P->info.id_hakim != id_hakim) {
        P = P->next;
    }
    return P;
}

adrHakim findHakimByNama(ListHakim LH, string nama) {
    adrHakim P = LH.first;
    while (P != nullptr && P->info.nama != nama) {
        P = P->next;
    }
    return P;
}

void printInfoHakim(ListHakim LH) {
    if (isEmptyHakim(LH)) {
        cout << "Daftar Hakim kosong." << endl;
    } else {
        adrHakim P = LH.first;
        int no = 1;
        while (P != nullptr) {
            cout << no << ". [" << P->info.id_hakim << "] " << P->info.nama
                 << " | Jabatan: " << P->info.jabatan
                 << " | Pengadilan: " << P->info.pengadilan << endl;
            no = no + 1;
            P = P->next;
        }
    }
}

void printHakimByPengadilan(ListHakim LH, string pengadilan) {
    if (isEmptyHakim(LH)) {
        cout << "Daftar Hakim kosong." << endl;
    } else {
        adrHakim P = LH.first;
        int no = 1;
        bool found = false;
        while (P != nullptr) {
            if (P->info.pengadilan == pengadilan) {
                cout << no << ". [" << P->info.id_hakim << "] " << P->info.nama
                     << " | Jabatan: " << P->info.jabatan
                     << " | Pengadilan: " << P->info.pengadilan << endl;
                no = no + 1;
                found = true;
            }
            P = P->next;
        }
        if (!found) {
            cout << "Tidak ada hakim di pengadilan " << pengadilan << "." << endl;
        }
    }
}

bool isTerdakwaReferenced(ListHakim LH, adrTerdakwa T) {
    bool found = false;
    if (T != nullptr) {
        adrHakim H = LH.first;
        while (H != nullptr && !found) {
            adrPerkara R = H->listPerkara.first;
            while (R != nullptr && !found) {
                if (R->terdakwa == T) {
                    found = true;
                }
                R = R->next;
            }
            H = H->next;
        }
    }
    return found;
}