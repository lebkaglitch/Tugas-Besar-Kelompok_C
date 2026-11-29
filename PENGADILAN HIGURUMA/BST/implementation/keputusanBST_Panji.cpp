#include "../header/keputusanBST.h"

bool isLessPutusan(infotypePutusan left, infotypePutusan right) {
    return left.nomor_putusan < right.nomor_putusan;
}

bool isEmptyBST(BST T) {
    return T.root == nullptr;
}

void createBST(BST &T) {
    T.root = nullptr;
}

adrPutusan alokasiPutusan(infotypePutusan x) {
    adrPutusan P = new nodePutusan;
    P->info = x;
    P->left = nullptr;
    P->right = nullptr;
    return P;
}

void dealokasiPutusan(adrPutusan &P) {
    if (P != nullptr) {
        delete P;
        P = nullptr;
    }
}

adrPutusan findPutusan(BST T, string nomor_putusan) {
    adrPutusan curr = T.root;
    while (curr != nullptr && curr->info.nomor_putusan != nomor_putusan) {
        if (nomor_putusan < curr->info.nomor_putusan) {
            curr = curr->left;
        } else {
            curr = curr->right;
        }
    }
    return curr;
}

void insertPutusan(BST &T, adrPutusan P) {
    if (P != nullptr) {
        if (isEmptyBST(T)) {
            T.root = P;
        } else {
            adrPutusan curr = T.root;
            adrPutusan parent = nullptr;
            bool duplikat = false;

            while (curr != nullptr && !duplikat) {
                parent = curr;
                if (P->info.nomor_putusan == curr->info.nomor_putusan) {
                    duplikat = true;
                } else if (isLessPutusan(P->info, curr->info)) {
                    curr = curr->left;
                } else {
                    curr = curr->right;
                }
            }

            if (!duplikat) {
                if (isLessPutusan(P->info, parent->info)) {
                    parent->left = P;
                } else {
                    parent->right = P;
                }
            }
        }
    }
}

infotypePutusan inputDataPutusan() {
    infotypePutusan x;
    cout << "Nomor Putusan (Unik) : ";
    cin >> x.nomor_putusan;
    cout << "Nomor Perkara        : ";
    cin >> x.nomor_perkara;
    cout << "ID Hakim             : ";
    cin >> x.id_hakim;
    cout << "ID Terdakwa          : ";
    cin >> x.id_terdakwa;
    cout << "Tanggal Putusan      : ";
    cin >> x.tanggal_putusan;
    cout << "Hasil Keputusan      : ";
    cin >> x.hasil_keputusan;
    cout << "Jenis Hukuman        : ";
    cin >> x.jenis_hukuman;
    cout << "Status Banding       : ";
    cin >> x.status_banding;
    return x;
}