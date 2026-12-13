#include "../../header/terdakwa.h"

bool isEmptyTerdakwa(ListTerdakwa LT) {
    return LT.first == nullptr;
}

void createListTerdakwa(ListTerdakwa &LT) {
    LT.first = nullptr;
    LT.last = nullptr;
}

adrTerdakwa alokasiTerdakwa(infotypeTerdakwa x) {
    adrTerdakwa P = new elmTerdakwa;
    P->info = x;
    P->next = nullptr;
    return P;
}

void dealokasiTerdakwa(adrTerdakwa &P) {
    if (P != nullptr) {
        delete P;
        P = nullptr;
    }
}

void insertFirstTerdakwa(ListTerdakwa &LT, adrTerdakwa P) {
    if (P != nullptr) {
        if (isEmptyTerdakwa(LT)) {
            P->next = nullptr;
            LT.first = P;
            LT.last = P;
        } else {
            P->next = LT.first;
            LT.first = P;
        }
    }
}

void insertAfterTerdakwa(ListTerdakwa &LT, adrTerdakwa Prec, adrTerdakwa P) {
    if (!isEmptyTerdakwa(LT) && P != nullptr && Prec != nullptr) {
        P->next = Prec->next;
        Prec->next = P;
        if (Prec == LT.last) {
            LT.last = P;
        }
    }
}

void insertLastTerdakwa(ListTerdakwa &LT, adrTerdakwa P) {
    if (P != nullptr) {
        P->next = nullptr;
        if (isEmptyTerdakwa(LT)) {
            LT.first = P;
            LT.last = P;
        } else {
            LT.last->next = P;
            LT.last = P;
        }
    }
}

adrTerdakwa findTerdakwaByAlamat(ListTerdakwa LT, string alamat) {
    adrTerdakwa P = LT.first;
    while (P != nullptr && P->info.alamat != alamat) {
        P = P->next;
    }
    return P;
}

void printTerdakwaById(ListTerdakwa LT, string id_terdakwa) {
    adrTerdakwa P = findTerdakwa(LT, id_terdakwa);
    if (P == nullptr) {
        cout << "Terdakwa dengan ID " << id_terdakwa << " tidak ditemukan." << endl;
    } else {
        cout << "[" << P->info.id_terdakwa << "] " << P->info.nama
             << " | Alamat: " << P->info.alamat << endl;
    }
}

infotypeTerdakwa inputDataTerdakwa() {
    infotypeTerdakwa x;
    cout << "ID Terdakwa   : ";
    cin >> x.id_terdakwa;
    cout << "Nama Terdakwa : ";
    cin >> x.nama;
    cout << "Alamat        : ";
    cin >> x.alamat;
    return x;
}