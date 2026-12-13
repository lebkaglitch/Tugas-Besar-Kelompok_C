#include "../../header/perkara.h"

bool isEmptyPerkara(ListPerkara LP) {
    return LP.first == nullptr;
}

void createListPerkara(ListPerkara &LP) {
    LP.first = nullptr;
    LP.last = nullptr;
}

adrPerkara alokasiPerkara(infotypePerkara x, adrTerdakwa T) {
    adrPerkara P = new elmPerkara;
    P->info = x;
    P->terdakwa = T;
    P->next = nullptr;
    P->prev = nullptr;
    return P;
}

void dealokasiPerkara(adrPerkara &P) {
    if (P != nullptr) {
        P->terdakwa = nullptr; // Putus referensi ke Child tanpa menghapus Child
        delete P;
        P = nullptr;
    }
}

void insertFirstPerkara(ListPerkara &LP, adrPerkara P) {
    if (P != nullptr) {
        P->prev = nullptr;
        if (isEmptyPerkara(LP)) {
            P->next = nullptr;
            LP.first = P;
            LP.last = P;
        } else {
            P->next = LP.first;
            LP.first->prev = P;
            LP.first = P;
        }
    }
}

void insertAfterPerkara(ListPerkara &LP, adrPerkara Prec, adrPerkara P) {
    if (!isEmptyPerkara(LP) && Prec != nullptr && P != nullptr) {
        P->next = Prec->next;
        P->prev = Prec;
        if (Prec->next != nullptr) {
            Prec->next->prev = P;
        } else {
            LP.last = P;
        }
        Prec->next = P;
    }
}

void insertLastPerkara(ListPerkara &LP, adrPerkara P) {
    if (P != nullptr) {
        P->next = nullptr;
        if (isEmptyPerkara(LP)) {
            P->prev = nullptr;
            LP.first = P;
            LP.last = P;
        } else {
            P->prev = LP.last;
            LP.last->next = P;
            LP.last = P;
        }
    }
}

adrPerkara findPerkaraByStatus(ListPerkara LP, string status_perkara) {
    adrPerkara P = LP.first;
    while (P != nullptr && P->info.status_perkara != status_perkara) {
        P = P->next;
    }
    return P;
}

void printPerkaraByPeran(ListPerkara LP, string peran_hakim) {
    if (isEmptyPerkara(LP)) {
        cout << "   (Belum ada perkara yang ditangani)" << endl;
    } else {
        adrPerkara P = LP.first;
        bool found = false;
        while (P != nullptr) {
            if (P->info.peran_hakim == peran_hakim) {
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
                found = true;
            }
            P = P->next;
        }
        if (!found) {
            cout << "   (Tidak ada perkara dengan peran " << peran_hakim << ")" << endl;
        }
    }
}

infotypePerkara inputDataPerkara() {
    infotypePerkara x;
    cout << "Nomor Perkara  : ";
    cin >> x.nomor_perkara;
    cout << "Tanggal Sidang : ";
    cin >> x.tanggal_sidang;
    cout << "Peran Hakim    : ";
    cin >> x.peran_hakim;
    cout << "Status Perkara : ";
    cin >> x.status_perkara;
    cout << "Biaya Perkara  : ";
    cin >> x.biaya_perkara;
    return x;
}