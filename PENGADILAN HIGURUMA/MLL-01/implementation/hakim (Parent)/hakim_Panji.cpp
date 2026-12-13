#include "../../header/hakim.h"

bool isEmptyHakim(ListHakim LH) {
    return LH.first == nullptr;
}

void createListHakim(ListHakim &LH) {
    LH.first = nullptr;
    LH.last = nullptr;
}

adrHakim alokasiHakim(infotypeHakim x) {
    adrHakim P = new elmHakim;
    P->info = x;
    P->next = nullptr;
    createListPerkara(P->listPerkara);
    return P;
}

void dealokasiHakim(adrHakim &P) {
    if (P != nullptr) {
        // Dealokasi seluruh elemen relasi perkara milik hakim ini terlebih dahulu
        adrPerkara curr = P->listPerkara.first;
        while (curr != nullptr) {
            adrPerkara temp = curr;
            curr = curr->next;
            dealokasiPerkara(temp);
        }
        P->listPerkara.first = nullptr;
        P->listPerkara.last = nullptr;

        // Dealokasi elemen hakim (terdakwa tidak ikut dihapus)
        delete P;
        P = nullptr;
    }
}

void insertFirstHakim(ListHakim &LH, adrHakim P) {
    if (P != nullptr) {
        if (isEmptyHakim(LH)) {
            P->next = nullptr;
            LH.first = P;
            LH.last = P;
        } else {
            P->next = LH.first;
            LH.first = P;
        }
    }
}

void insertAfterHakim(ListHakim &LH, adrHakim Prec, adrHakim P) {
    if (!isEmptyHakim(LH) && P != nullptr && Prec != nullptr) {
        P->next = Prec->next;
        Prec->next = P;
        if (Prec == LH.last) {
            LH.last = P;
        }
    }
}

void insertLastHakim(ListHakim &LH, adrHakim P) {
    if (P != nullptr) {
        P->next = nullptr;
        if (isEmptyHakim(LH)) {
            LH.first = P;
            LH.last = P;
        } else {
            LH.last->next = P;
            LH.last = P;
        }
    }
}

adrHakim findHakimByPengadilan(ListHakim LH, string pengadilan) {
    adrHakim P = LH.first;
    while (P != nullptr && P->info.pengadilan != pengadilan) {
        P = P->next;
    }
    return P;
}

void printHakimByJabatan(ListHakim LH, string jabatan) {
    if (isEmptyHakim(LH)) {
        cout << "Daftar Hakim kosong." << endl;
    } else {
        adrHakim P = LH.first;
        int no = 1;
        bool found = false;
        while (P != nullptr) {
            if (P->info.jabatan == jabatan) {
                cout << no << ". [" << P->info.id_hakim << "] " << P->info.nama
                     << " | Jabatan: " << P->info.jabatan
                     << " | Pengadilan: " << P->info.pengadilan << endl;
                no = no + 1;
                found = true;
            }
            P = P->next;
        }
        if (!found) {
            cout << "Tidak ada hakim dengan jabatan " << jabatan << "." << endl;
        }
    }
}

infotypeHakim inputDataHakim() {
    infotypeHakim x;
    cout << "ID Hakim   : ";
    cin >> x.id_hakim;
    cout << "Nama Hakim : ";
    cin >> x.nama;
    cout << "Jabatan    : ";
    cin >> x.jabatan;
    cout << "Pengadilan : ";
    cin >> x.pengadilan;
    return x;
}