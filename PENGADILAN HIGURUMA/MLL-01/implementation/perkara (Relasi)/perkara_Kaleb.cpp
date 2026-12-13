#include "../../header/perkara.h"

void deleteFirstPerkara(ListPerkara &LP, adrPerkara &P) {
    if (isEmptyPerkara(LP)) {
        P = nullptr;
    } else {
        P = LP.first;
        if (LP.first == LP.last) {
            LP.first = nullptr;
            LP.last = nullptr;
        } else {
            LP.first = LP.first->next;
            LP.first->prev = nullptr;
        }
        P->next = nullptr;
        P->prev = nullptr;
    }
}

void deleteAfterPerkara(ListPerkara &LP, adrPerkara Prec, adrPerkara &P) {
    if (isEmptyPerkara(LP) || Prec == nullptr || Prec->next == nullptr) {
        P = nullptr;
    } else {
        P = Prec->next;
        Prec->next = P->next;
        if (P->next != nullptr) {
            P->next->prev = Prec;
        } else {
            LP.last = Prec;
        }
        P->next = nullptr;
        P->prev = nullptr;
    }
}

void deleteLastPerkara(ListPerkara &LP, adrPerkara &P) {
    if (isEmptyPerkara(LP)) {
        P = nullptr;
    } else {
        P = LP.last;
        if (LP.first == LP.last) {
            LP.first = nullptr;
            LP.last = nullptr;
        } else {
            LP.last = LP.last->prev;
            LP.last->next = nullptr;
        }
        P->next = nullptr;
        P->prev = nullptr;
    }
}

adrPerkara findPerkara(ListPerkara LP, string nomor_perkara) {
    adrPerkara P = LP.first;
    while (P != nullptr && P->info.nomor_perkara != nomor_perkara) {
        P = P->next;
    }
    return P;
}

adrPerkara findPerkaraByTerdakwa(ListPerkara LP, string id_terdakwa) {
    adrPerkara P = LP.first;
    bool found = false;
    while (P != nullptr && !found) {
        if (P->terdakwa != nullptr && P->terdakwa->info.id_terdakwa == id_terdakwa) {
            found = true;
        } else {
            P = P->next;
        }
    }
    return P;
}

void printInfoPerkara(ListPerkara LP) {
    if (isEmptyPerkara(LP)) {
        cout << "   (Belum ada perkara yang ditangani)" << endl;
    } else {
        adrPerkara P = LP.first;
        while (P != nullptr) {
            cout << "   - No. Perkara: " << P->info.nomor_perkara
                 << " | Tgl Sidang: " << P->info.tanggal_sidang
                 << " | Peran: " << P->info.peran_hakim
                 << " | Status: " << P->info.status_perkara
                 << " | Biaya: Rp" << P->info.biaya_perkara;
            if (P->terdakwa != nullptr) {
                cout << " | Terdakwa: " << P->terdakwa->info.nama
                     << " (" << P->terdakwa->info.id_terdakwa << ")";
            }
            cout << endl;
            P = P->next;
        }
    }
}

void printPerkaraReverse(ListPerkara LP) {
    if (isEmptyPerkara(LP)) {
        cout << "   (Belum ada perkara yang ditangani)" << endl;
    } else {
        adrPerkara P = LP.last;
        while (P != nullptr) {
            cout << "   - No. Perkara: " << P->info.nomor_perkara
                 << " | Tgl Sidang: " << P->info.tanggal_sidang
                 << " | Peran: " << P->info.peran_hakim
                 << " | Status: " << P->info.status_perkara
                 << " | Biaya: Rp" << P->info.biaya_perkara;
            if (P->terdakwa != nullptr) {
                cout << " | Terdakwa: " << P->terdakwa->info.nama
                     << " (" << P->terdakwa->info.id_terdakwa << ")";
            }
            cout << endl;
            P = P->prev;
        }
    }
}