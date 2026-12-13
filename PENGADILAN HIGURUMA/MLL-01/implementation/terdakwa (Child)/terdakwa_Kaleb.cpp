#include "../../header/terdakwa.h"

void deleteFirstTerdakwa(ListTerdakwa &LT, adrTerdakwa &P) {
    if (isEmptyTerdakwa(LT)) {
        P = nullptr;
    } else {
        P = LT.first;
        if (LT.first == LT.last) {
            LT.first = nullptr;
            LT.last = nullptr;
        } else {
            LT.first = LT.first->next;
            P->next = nullptr;
        }
    }
}

void deleteAfterTerdakwa(ListTerdakwa &LT, adrTerdakwa Prec, adrTerdakwa &P) {
    if (isEmptyTerdakwa(LT) || Prec == nullptr || Prec->next == nullptr) {
        P = nullptr;
    } else {
        P = Prec->next;
        Prec->next = P->next;
        if (P == LT.last) {
            LT.last = Prec;
        }
        P->next = nullptr;
    }
}

void deleteLastTerdakwa(ListTerdakwa &LT, adrTerdakwa &P) {
    if (isEmptyTerdakwa(LT)) {
        P = nullptr;
    } else if (LT.first == LT.last) {
        P = LT.first;
        LT.first = nullptr;
        LT.last = nullptr;
    } else {
        // Karena SLL (tanpa prev), telusuri hingga elemen tepat sebelum last
        adrTerdakwa prevLast = LT.first;
        while (prevLast->next != LT.last) {
            prevLast = prevLast->next;
        }
        P = LT.last;
        LT.last = prevLast;
        LT.last->next = nullptr;
        P->next = nullptr;
    }
}

adrTerdakwa findTerdakwa(ListTerdakwa LT, string id_terdakwa) {
    adrTerdakwa P = LT.first;
    while (P != nullptr && P->info.id_terdakwa != id_terdakwa) {
        P = P->next;
    }
    return P;
}

adrTerdakwa findTerdakwaByNama(ListTerdakwa LT, string nama) {
    adrTerdakwa P = LT.first;
    while (P != nullptr && P->info.nama != nama) {
        P = P->next;
    }
    return P;
}

void printInfoTerdakwa(ListTerdakwa LT) {
    if (isEmptyTerdakwa(LT)) {
        cout << "Daftar Terdakwa kosong." << endl;
    } else {
        adrTerdakwa P = LT.first;
        int no = 1;
        while (P != nullptr) {
            cout << no << ". [" << P->info.id_terdakwa << "] " << P->info.nama
                 << " | Alamat: " << P->info.alamat << endl;
            no = no + 1;
            P = P->next;
        }
    }
}

void printTerdakwaByAlamat(ListTerdakwa LT, string alamat) {
    if (isEmptyTerdakwa(LT)) {
        cout << "Daftar Terdakwa kosong." << endl;
    } else {
        adrTerdakwa P = LT.first;
        int no = 1;
        bool found = false;
        while (P != nullptr) {
            if (P->info.alamat == alamat) {
                cout << no << ". [" << P->info.id_terdakwa << "] " << P->info.nama
                     << " | Alamat: " << P->info.alamat << endl;
                no = no + 1;
                found = true;
            }
            P = P->next;
        }
        if (!found) {
            cout << "Tidak ada terdakwa dengan alamat " << alamat << "." << endl;
        }
    }
}