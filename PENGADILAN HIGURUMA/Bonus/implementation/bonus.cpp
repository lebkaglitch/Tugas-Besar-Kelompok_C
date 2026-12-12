#include "../header/bonus.h" //Di kerjakan oleh Agung Kaleb Sasau_103012500211

string toLowerBonus(string s) {
    string res = s;
    int n = res.length();
    for (int i = 0; i < n; i++) {
        if (res[i] >= 'A' && res[i] <= 'Z') {
            res[i] = res[i] + 32;
        }
    }
    return res;
}

void tampilkanKeputusanTerdakwa(adrPutusan root, string idTerdakwa, int &jumlah) {
    if (root != nullptr) {
        tampilkanKeputusanTerdakwa(root->left, idTerdakwa, jumlah);

        if (root->info.id_terdakwa == idTerdakwa) {
            jumlah = jumlah + 1;
            cout << "   - [" << root->info.nomor_putusan << "] Perkara: " << root->info.nomor_perkara
                 << " | Tgl: " << root->info.tanggal_putusan
                 << " | Hasil: " << root->info.hasil_keputusan
                 << " | Hukuman: " << root->info.jenis_hukuman
                 << " | Status Banding: " << root->info.status_banding << endl;
        }

        tampilkanKeputusanTerdakwa(root->right, idTerdakwa, jumlah);
    }
}

void rekursifJenisKeputusan(adrPutusan root, string jenisList[], int jumlahList[],
                            int &banyakJenis, int &total) {
    if (root != nullptr) {
        rekursifJenisKeputusan(root->left, jenisList, jumlahList, banyakJenis, total);

        total = total + 1;
        string key = toLowerBonus(root->info.hasil_keputusan);
        bool ketemu = false;
        int i = 0;
        while (i < banyakJenis && !ketemu) {
            if (toLowerBonus(jenisList[i]) == key) {
                jumlahList[i] = jumlahList[i] + 1;
                ketemu = true;
            }
            i = i + 1;
        }
        if (!ketemu && banyakJenis < 100) {
            jenisList[banyakJenis] = root->info.hasil_keputusan;
            jumlahList[banyakJenis] = 1;
            banyakJenis = banyakJenis + 1;
        }

        rekursifJenisKeputusan(root->right, jenisList, jumlahList, banyakJenis, total);
    }
}

void bonus1(ListHakim &LH, ListTerdakwa &LT, BST &T) {
    cout << "\n=== INFORMASI TERDAKWA & KEPUTUSAN YANG DIJALANI ===" << endl;
    if (isEmptyTerdakwa(LT)) {
        cout << "Daftar Terdakwa masih kosong." << endl;
    } else {
        adrTerdakwa TD = LT.first;
        int no = 1;
        while (TD != nullptr) {
            cout << no << ". [" << TD->info.id_terdakwa << "] " << TD->info.nama
                 << " | Alamat: " << TD->info.alamat << endl;

            int jumlah = 0;
            tampilkanKeputusanTerdakwa(T.root, TD->info.id_terdakwa, jumlah);
            if (jumlah == 0) {
                cout << "   (Belum memiliki keputusan persidangan)" << endl;
            }
            no = no + 1;
            TD = TD->next;
        }
    }
}

void bonus2(ListHakim &LH, ListTerdakwa &LT, BST &T) {
    cout << "\n=== CARI PERKARA BERDASARKAN STATUS PERSIDANGAN ===" << endl;
    if (isEmptyHakim(LH)) {
        cout << "Daftar Hakim masih kosong." << endl;
    } else {
        string statusCari;
        cout << "Masukkan Status Persidangan (misal: Putus / Sidang_Lanjutan): ";
        cin >> statusCari;
        string keyStatus = toLowerBonus(statusCari);

        adrHakim H = LH.first;
        int jumlahKetemu = 0;
        while (H != nullptr) {
            adrPerkara P = H->listPerkara.first;
            while (P != nullptr) {
                if (toLowerBonus(P->info.status_perkara) == keyStatus) {
                    jumlahKetemu = jumlahKetemu + 1;
                    cout << jumlahKetemu << ". No. Perkara: " << P->info.nomor_perkara
                         << " | Status: " << P->info.status_perkara
                         << " | Tgl Sidang: " << P->info.tanggal_sidang
                         << " | Biaya: Rp" << P->info.biaya_perkara << endl;
                    cout << "   Hakim: [" << H->info.id_hakim << "] " << H->info.nama
                         << " (" << P->info.peran_hakim << ")";
                    if (P->terdakwa != nullptr) {
                        cout << " | Terdakwa: [" << P->terdakwa->info.id_terdakwa << "] "
                             << P->terdakwa->info.nama;
                    }
                    cout << endl;
                }
                P = P->next;
            }
            H = H->next;
        }

        if (jumlahKetemu == 0) {
            cout << "Tidak ditemukan perkara dengan status \"" << statusCari << "\"." << endl;
        }
    }
}

void bonus3(ListHakim &LH, ListTerdakwa &LT, BST &T) {
    cout << "\n=== REKAPITULASI PUTUSAN BERDASARKAN JENIS KEPUTUSAN ===" << endl;
    if (isEmptyBST(T)) {
        cout << "Data Putusan (BST) masih kosong." << endl;
    } else {
        string jenisList[100];
        int jumlahList[100];
        int banyakJenis = 0;
        int total = 0;

        rekursifJenisKeputusan(T.root, jenisList, jumlahList, banyakJenis, total);

        for (int i = 0; i < banyakJenis; i++) {
            cout << (i + 1) << ". Jenis Keputusan: " << jenisList[i]
                 << " -> " << jumlahList[i] << " putusan" << endl;
        }
        cout << "----------------------------------------------" << endl;
        cout << "Total Seluruh Putusan : " << total << " putusan" << endl;
    }
}
