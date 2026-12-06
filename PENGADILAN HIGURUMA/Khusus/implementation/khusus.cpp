#include "../header/khusus.h" //Di kerjakan oleh Muhammad Panji Adirangga_103012500229
#include <cstdlib>

string toLowerKhusus(string s) {
    string res = s;
    int n = res.length();
    for (int i = 0; i < n; i++) {
        if (res[i] >= 'A' && res[i] <= 'Z') {
            res[i] = res[i] + 32;
        }
    }
    return res;
}

string buatNomorPutusanUnik(BST T) {
    string kode = "";
    bool sudahAda = true;
    while (sudahAda) {
        int angka = 100 + (rand() % 900); // Acak 3 digit: 100 - 999
        int d1 = angka / 100;
        int d2 = (angka / 10) % 10;
        int d3 = angka % 10;

        string angkaStr = "000";
        angkaStr[0] = '0' + d1;
        angkaStr[1] = '0' + d2;
        angkaStr[2] = '0' + d3;

        kode = "PTS-" + angkaStr;
        if (findPutusan(T, kode) == nullptr) {
            sudahAda = false;
        }
    }
    return kode;
}

void rekursifRekapHakim(adrPutusan root, string idHakim,
                        string jenisList[], int jumlahList[],
                        int &banyakJenis, int &totalPutusan) {
    if (root != nullptr) {
        rekursifRekapHakim(root->left, idHakim, jenisList, jumlahList, banyakJenis, totalPutusan);

        if (root->info.id_hakim == idHakim) {
            totalPutusan = totalPutusan + 1;
            string key = toLowerKhusus(root->info.hasil_keputusan);
            bool ketemu = false;
            int i = 0;
            while (i < banyakJenis && !ketemu) {
                if (toLowerKhusus(jenisList[i]) == key) {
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
        }

        rekursifRekapHakim(root->right, idHakim, jenisList, jumlahList, banyakJenis, totalPutusan);
    }
}

int hitungBandingTerdakwa(adrPutusan root, string idTerdakwa) {
    if (root == nullptr) {
        return 0;
    }
    int hitung = 0;
    if (root->info.id_terdakwa == idTerdakwa &&
        toLowerKhusus(root->info.status_banding) == "banding") {
        hitung = 1;
    }
    return hitung
         + hitungBandingTerdakwa(root->left, idTerdakwa)
         + hitungBandingTerdakwa(root->right, idTerdakwa);
}

void khusus1(ListHakim &LH, ListTerdakwa &LT, BST &T) {
    cout << "\n=== PENCATATAN PUTUSAN & PEMBARUAN PERKARA ===" << endl;
    if (isEmptyHakim(LH) || isEmptyTerdakwa(LT)) {
        cout << "Data Hakim atau Terdakwa masih kosong." << endl;
    } else {
        string idHakim, idTerdakwa, noPerkara;
        cout << "Masukkan ID Hakim        : ";
        cin >> idHakim;
        adrHakim H = findHakim(LH, idHakim);

        if (H == nullptr) {
            cout << "Gagal: Hakim dengan ID " << idHakim << " tidak ditemukan." << endl;
        } else {
            cout << "\nDaftar Perkara yang Ditangani " << H->info.nama << ":" << endl;
            printInfoPerkara(H->listPerkara);

            cout << "\nMasukkan ID Terdakwa     : ";
            cin >> idTerdakwa;
            adrTerdakwa TD = findTerdakwa(LT, idTerdakwa);

            if (TD == nullptr) {
                cout << "Gagal: Terdakwa dengan ID " << idTerdakwa << " tidak ditemukan." << endl;
            } else {
                cout << "Masukkan Nomor Perkara   : ";
                cin >> noPerkara;
                adrPerkara P = findPerkara(H->listPerkara, noPerkara);

                if (P == nullptr || P->terdakwa != TD) {
                    cout << "Gagal: Perkara " << noPerkara << " antara Hakim " << idHakim
                         << " dan Terdakwa " << idTerdakwa << " tidak ditemukan." << endl;
                } else {
                    // Pembaruan status dan biaya perkara pada relasi MLL
                    cout << "\n--- Pembaruan Data Perkara (gunakan _ pengganti spasi) ---" << endl;
                    cout << "Status Perkara Lama      : " << P->info.status_perkara << endl;
                    cout << "Status Perkara Baru      : ";
                    cin >> P->info.status_perkara;
                    cout << "Biaya Perkara Lama       : Rp" << P->info.biaya_perkara << endl;
                    cout << "Biaya Perkara Baru (Rp)  : ";
                    cin >> P->info.biaya_perkara;

                    // Pencatatan putusan persidangan ke BST
                    cout << "\n--- Detail Putusan Persidangan (gunakan _ pengganti spasi) ---" << endl;
                    infotypePutusan putusan;
                    putusan.nomor_putusan = buatNomorPutusanUnik(T);
                    putusan.nomor_perkara = noPerkara;
                    putusan.id_hakim = idHakim;
                    putusan.id_terdakwa = idTerdakwa;

                    cout << "Tanggal Putusan          : ";
                    cin >> putusan.tanggal_putusan;
                    cout << "Hasil Keputusan          : ";
                    cin >> putusan.hasil_keputusan;
                    cout << "Jenis Hukuman            : ";
                    cin >> putusan.jenis_hukuman;
                    cout << "Status Banding (Banding/Tidak_Banding) : ";
                    cin >> putusan.status_banding;

                    insertPutusan(T, alokasiPutusan(putusan));

                    cout << "\nBerhasil! Status & biaya perkara diperbarui, serta putusan disimpan ke BST"
                         << " dengan Nomor Putusan: " << putusan.nomor_putusan << endl;
                }
            }
        }
    }
}

void khusus2(ListHakim &LH, ListTerdakwa &LT, BST &T) {
    cout << "\n=== SIMPAN PUTUSAN KE BST (NOMOR PUTUSAN UNIK & ACAK) ===" << endl;
    if (isEmptyHakim(LH) || isEmptyTerdakwa(LT)) {
        cout << "Data Hakim atau Terdakwa masih kosong." << endl;
    } else {
        string idHakim, idTerdakwa, noPerkara;
        cout << "ID Hakim        : ";
        cin >> idHakim;
        adrHakim H = findHakim(LH, idHakim);

        if (H == nullptr) {
            cout << "Gagal: ID Hakim tidak ditemukan." << endl;
        } else {
            cout << "ID Terdakwa     : ";
            cin >> idTerdakwa;
            adrTerdakwa TD = findTerdakwa(LT, idTerdakwa);

            if (TD == nullptr) {
                cout << "Gagal: ID Terdakwa tidak ditemukan." << endl;
            } else {
                cout << "Nomor Perkara   : ";
                cin >> noPerkara;
                adrPerkara P = findPerkara(H->listPerkara, noPerkara);

                if (P == nullptr || P->terdakwa != TD) {
                    cout << "Gagal: Perkara tidak sesuai dengan pasangan Hakim & Terdakwa tersebut." << endl;
                } else {
                    cout << "(Gunakan tanda _ sebagai pengganti spasi)" << endl;
                    infotypePutusan putusan;
                    putusan.nomor_putusan = buatNomorPutusanUnik(T);
                    putusan.nomor_perkara = noPerkara;
                    putusan.id_hakim = idHakim;
                    putusan.id_terdakwa = idTerdakwa;

                    cout << "Tanggal Putusan : ";
                    cin >> putusan.tanggal_putusan;
                    cout << "Hasil Keputusan : ";
                    cin >> putusan.hasil_keputusan;
                    cout << "Jenis Hukuman   : ";
                    cin >> putusan.jenis_hukuman;
                    cout << "Status Banding (Banding/Tidak_Banding) : ";
                    cin >> putusan.status_banding;

                    insertPutusan(T, alokasiPutusan(putusan));
                    P->info.status_perkara = "Putus";

                    cout << "\nPutusan berhasil dimasukkan ke BST dengan Nomor Putusan acak: "
                         << putusan.nomor_putusan << endl;
                }
            }
        }
    }
}

void khusus3(ListHakim &LH, ListTerdakwa &LT, BST &T) {
    cout << "\n=== REKAPITULASI HASIL KEPUTUSAN SETIAP HAKIM ===" << endl;
    if (isEmptyHakim(LH)) {
        cout << "Daftar Hakim masih kosong." << endl;
    } else {
        adrHakim H = LH.first;
        int no = 1;
        while (H != nullptr) {
            string jenisList[100];
            int jumlahList[100];
            int banyakJenis = 0;
            int totalPutusan = 0;

            rekursifRekapHakim(T.root, H->info.id_hakim, jenisList, jumlahList, banyakJenis, totalPutusan);

            cout << no << ". [" << H->info.id_hakim << "] " << H->info.nama
                 << " | Jabatan: " << H->info.jabatan
                 << " | Pengadilan: " << H->info.pengadilan << endl;
            cout << "   Total Putusan Tercatat : " << totalPutusan << endl;

            if (totalPutusan == 0) {
                cout << "   Rekap Hasil Keputusan  : (Belum ada putusan)" << endl;
            } else {
                cout << "   Rekap Hasil Keputusan  : ";
                for (int i = 0; i < banyakJenis; i++) {
                    cout << jenisList[i] << " (" << jumlahList[i] << ")";
                    if (i + 1 < banyakJenis) {
                        cout << ", ";
                    }
                }
                cout << endl;
            }
            no = no + 1;
            H = H->next;
        }
    }
}

void khusus4(ListHakim &LH, ListTerdakwa &LT, BST &T) {
    cout << "\n=== TERDAKWA DENGAN JUMLAH BANDING TERBANYAK ===" << endl;
    if (isEmptyTerdakwa(LT)) {
        cout << "Daftar Terdakwa masih kosong." << endl;
    } else if (isEmptyBST(T)) {
        cout << "Data Putusan (BST) masih kosong." << endl;
    } else {
        int maxBanding = 0;
        adrTerdakwa curr = LT.first;
        while (curr != nullptr) {
            int jumlah = hitungBandingTerdakwa(T.root, curr->info.id_terdakwa);
            if (jumlah > maxBanding) {
                maxBanding = jumlah;
            }
            curr = curr->next;
        }

        if (maxBanding == 0) {
            cout << "Belum ada terdakwa yang mengajukan banding." << endl;
        } else {
            cout << "Jumlah Banding Tertinggi: " << maxBanding << " kali" << endl;
            curr = LT.first;
            while (curr != nullptr) {
                int jumlah = hitungBandingTerdakwa(T.root, curr->info.id_terdakwa);
                if (jumlah == maxBanding) {
                    cout << "- [" << curr->info.id_terdakwa << "] " << curr->info.nama
                         << " | Alamat: " << curr->info.alamat
                         << " | Total Banding: " << jumlah << endl;
                }
                curr = curr->next;
            }
        }
    }
}
