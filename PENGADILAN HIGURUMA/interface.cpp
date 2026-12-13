#include "interface.h"
#include <cstdlib>

void tampilkanSemuaData(ListHakim LH, ListTerdakwa LT, BST T) {
    system("cls");
    cout << "\n================ DAFTAR HAKIM (PARENT - SLL) ================" << endl;
    printInfoHakim(LH);

    cout << "\n=============== DAFTAR TERDAKWA (CHILD - SLL) ===============" << endl;
    printInfoTerdakwa(LT);

    cout << "\n======== DAFTAR PENANGANAN PERKARA (RELASI - DLL) ===========" << endl;
    if (isEmptyHakim(LH)) {
        cout << "Belum ada data hakim dan perkara." << endl;
    } else {
        adrHakim H = LH.first;
        while (H != nullptr) {
            cout << "Hakim: " << H->info.nama << " [" << H->info.id_hakim << "]" << endl;
            printInfoPerkara(H->listPerkara);
            H = H->next;
        }
    }

    cout << "\n========== PUTUSAN PERSIDANGAN (BST - IN ORDER) =============" << endl;
    if (isEmptyBST(T)) {
        cout << "Data putusan BST kosong." << endl;
    } else {
        printInOrder(T.root);
    }
    cout << "=============================================================\n" << endl;
}

void menuHakim(ListHakim &LH) {
    system("cls");
    int pilih = -1;
    while (pilih != 0) {
        cout << "\n--- MENU HAKIM (PARENT - SLL) ---" << endl;
        cout << "1. Tambah Hakim" << endl;
        cout << "2. Tampilkan Semua Hakim" << endl;
        cout << "3. Cari Hakim (by ID)" << endl;
        cout << "4. Cari Hakim (by Nama)" << endl;
        cout << "5. Cari Hakim (by Pengadilan)" << endl;
        cout << "6. Tampilkan Hakim per Pengadilan" << endl;
        cout << "7. Tampilkan Hakim per Jabatan" << endl;
        cout << "8. Hapus Hakim (by ID)" << endl;
        cout << "0. Kembali" << endl;
        cout << "Pilih: ";
        cin >> pilih;
        system("cls");

        if (pilih == 1) {
            cout << "(Gunakan tanda _ sebagai pengganti spasi)" << endl;
            infotypeHakim x = inputDataHakim();
            if (findHakim(LH, x.id_hakim) != nullptr) {
                cout << "Gagal: ID Hakim sudah terdaftar." << endl;
            } else {
                insertLastHakim(LH, alokasiHakim(x));
                cout << "Data hakim berhasil ditambahkan." << endl;
            }
        } else if (pilih == 2) {
            printInfoHakim(LH);
        } else if (pilih == 3) {
            string id;
            cout << "Masukkan ID Hakim: ";
            cin >> id;
            adrHakim H = findHakim(LH, id);
            if (H != nullptr) {
                cout << "Ditemukan: [" << H->info.id_hakim << "] " << H->info.nama
                     << " | " << H->info.jabatan << " | " << H->info.pengadilan << endl;
            } else {
                cout << "Hakim tidak ditemukan." << endl;
            }
        } else if (pilih == 4) {
            string nama;
            cout << "Masukkan Nama Hakim (gunakan _ pengganti spasi): ";
            cin >> nama;
            adrHakim H = findHakimByNama(LH, nama);
            if (H != nullptr) {
                cout << "Ditemukan: [" << H->info.id_hakim << "] " << H->info.nama
                     << " | " << H->info.jabatan << " | " << H->info.pengadilan << endl;
            } else {
                cout << "Hakim dengan nama " << nama << " tidak ditemukan." << endl;
            }
        } else if (pilih == 5) {
            string pengadilan;
            cout << "Masukkan Nama Pengadilan (misal: PN_Bandung): ";
            cin >> pengadilan;
            adrHakim H = findHakimByPengadilan(LH, pengadilan);
            if (H != nullptr) {
                cout << "Hakim pertama ditemukan: [" << H->info.id_hakim << "] " << H->info.nama
                     << " | " << H->info.jabatan << " | " << H->info.pengadilan << endl;
            } else {
                cout << "Tidak ada hakim di pengadilan " << pengadilan << "." << endl;
            }
        } else if (pilih == 6) {
            string pengadilan;
            cout << "Masukkan Nama Pengadilan (misal: PN_Bandung): ";
            cin >> pengadilan;
            printHakimByPengadilan(LH, pengadilan);
        } else if (pilih == 7) {
            string jabatan;
            cout << "Masukkan Jabatan (misal: Hakim_Ketua): ";
            cin >> jabatan;
            printHakimByJabatan(LH, jabatan);
        } else if (pilih == 8) {
            string id;
            cout << "Masukkan ID Hakim yang akan dihapus: ";
            cin >> id;
            adrHakim target = findHakim(LH, id);
            if (target == nullptr) {
                cout << "Hakim tidak ditemukan." << endl;
            } else {
                adrHakim deleted = nullptr;
                if (target == LH.first) {
                    deleteFirstHakim(LH, deleted);
                } else if (target == LH.last) {
                    deleteLastHakim(LH, deleted);
                } else {
                    adrHakim prec = LH.first;
                    while (prec != nullptr && prec->next != target) {
                        prec = prec->next;
                    }
                    if (prec != nullptr) {
                        deleteAfterHakim(LH, prec, deleted);
                    }
                }
                dealokasiHakim(deleted);
                cout << "Hakim beserta relasi perkaranya berhasil dihapus." << endl;
            }
        } else if (pilih != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}

void menuTerdakwa(ListTerdakwa &LT, ListHakim LH) {
    system("cls");
    int pilih = -1;
    while (pilih != 0) {
        cout << "\n--- MENU TERDAKWA (CHILD - SLL) ---" << endl;
        cout << "1. Tambah Terdakwa" << endl;
        cout << "2. Tampilkan Semua Terdakwa" << endl;
        cout << "3. Tampilkan Detail Terdakwa (by ID)" << endl;
        cout << "4. Cari Terdakwa (by ID)" << endl;
        cout << "5. Cari Terdakwa (by Nama)" << endl;
        cout << "6. Cari Terdakwa (by Alamat)" << endl;
        cout << "7. Tampilkan Terdakwa per Alamat" << endl;
        cout << "8. Hapus Terdakwa (by ID)" << endl;
        cout << "0. Kembali" << endl;
        cout << "Pilih: ";
        cin >> pilih;
        system("cls");

        if (pilih == 1) {
            cout << "(Gunakan tanda _ sebagai pengganti spasi)" << endl;
            infotypeTerdakwa x = inputDataTerdakwa();
            if (findTerdakwa(LT, x.id_terdakwa) != nullptr) {
                cout << "Gagal: ID Terdakwa sudah terdaftar." << endl;
            } else {
                insertLastTerdakwa(LT, alokasiTerdakwa(x));
                cout << "Data terdakwa berhasil ditambahkan." << endl;
            }
        } else if (pilih == 2) {
            printInfoTerdakwa(LT);
        } else if (pilih == 3) {
            string id;
            cout << "Masukkan ID Terdakwa: ";
            cin >> id;
            printTerdakwaById(LT, id);
        } else if (pilih == 4) {
            string id;
            cout << "Masukkan ID Terdakwa: ";
            cin >> id;
            adrTerdakwa T = findTerdakwa(LT, id);
            if (T != nullptr) {
                cout << "Ditemukan: [" << T->info.id_terdakwa << "] " << T->info.nama
                     << " | Alamat: " << T->info.alamat << endl;
            } else {
                cout << "Terdakwa tidak ditemukan." << endl;
            }
        } else if (pilih == 5) {
            string nama;
            cout << "Masukkan Nama Terdakwa (gunakan _ pengganti spasi): ";
            cin >> nama;
            adrTerdakwa T = findTerdakwaByNama(LT, nama);
            if (T != nullptr) {
                cout << "Ditemukan: [" << T->info.id_terdakwa << "] " << T->info.nama
                     << " | Alamat: " << T->info.alamat << endl;
            } else {
                cout << "Terdakwa dengan nama " << nama << " tidak ditemukan." << endl;
            }
        } else if (pilih == 6) {
            string alamat;
            cout << "Masukkan Alamat Terdakwa (gunakan _ pengganti spasi): ";
            cin >> alamat;
            adrTerdakwa T = findTerdakwaByAlamat(LT, alamat);
            if (T != nullptr) {
                cout << "Terdakwa pertama ditemukan: [" << T->info.id_terdakwa << "] " << T->info.nama
                     << " | Alamat: " << T->info.alamat << endl;
            } else {
                cout << "Tidak ada terdakwa dengan alamat " << alamat << "." << endl;
            }
        } else if (pilih == 7) {
            string alamat;
            cout << "Masukkan Alamat (gunakan _ pengganti spasi): ";
            cin >> alamat;
            printTerdakwaByAlamat(LT, alamat);
        } else if (pilih == 8) {
            string id;
            cout << "Masukkan ID Terdakwa yang akan dihapus: ";
            cin >> id;
            adrTerdakwa target = findTerdakwa(LT, id);
            if (target == nullptr) {
                cout << "Terdakwa tidak ditemukan." << endl;
            } else if (isTerdakwaReferenced(LH, target)) {
                cout << "Gagal: Terdakwa masih terhubung pada data perkara." << endl;
            } else {
                adrTerdakwa deleted = nullptr;
                if (target == LT.first) {
                    deleteFirstTerdakwa(LT, deleted);
                } else if (target == LT.last) {
                    deleteLastTerdakwa(LT, deleted);
                } else {
                    adrTerdakwa prec = LT.first;
                    while (prec != nullptr && prec->next != target) {
                        prec = prec->next;
                    }
                    if (prec != nullptr) {
                        deleteAfterTerdakwa(LT, prec, deleted);
                    }
                }
                dealokasiTerdakwa(deleted);
                cout << "Data terdakwa berhasil dihapus." << endl;
            }
        } else if (pilih != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}

void menuPerkara(ListHakim &LH, ListTerdakwa LT) {
    system("cls");
    int pilih = -1;
    while (pilih != 0) {
        cout << "\n--- MENU PENANGANAN PERKARA (RELASI - DLL) ---" << endl;
        cout << "1. Tambah Perkara (Hubungkan Hakim & Terdakwa)" << endl;
        cout << "2. Tampilkan Semua Perkara per Hakim" << endl;
        cout << "3. Tampilkan Semua Perkara Terbalik (Reverse DLL)" << endl;
        cout << "4. Tampilkan Perkara per Peran Hakim" << endl;
        cout << "5. Cari Perkara (by Nomor Perkara pada Hakim)" << endl;
        cout << "6. Cari Perkara (by ID Terdakwa pada Hakim)" << endl;
        cout << "7. Cari Perkara (by Status pada Hakim)" << endl;
        cout << "8. Hapus Perkara pada Hakim" << endl;
        cout << "0. Kembali" << endl;
        cout << "Pilih: ";
        cin >> pilih;
        system("cls");

        if (pilih == 1) {
            string idHakim, idTerdakwa;
            cout << "ID Hakim    : ";
            cin >> idHakim;
            cout << "ID Terdakwa : ";
            cin >> idTerdakwa;

            adrHakim H = findHakim(LH, idHakim);
            adrTerdakwa T = findTerdakwa(LT, idTerdakwa);

            if (H == nullptr) {
                cout << "Gagal: Hakim tidak ditemukan." << endl;
            } else if (T == nullptr) {
                cout << "Gagal: Terdakwa tidak ditemukan." << endl;
            } else {
                cout << "(Gunakan tanda _ sebagai pengganti spasi)" << endl;
                infotypePerkara x = inputDataPerkara();
                if (findPerkara(H->listPerkara, x.nomor_perkara) != nullptr) {
                    cout << "Gagal: Nomor perkara sudah ada pada hakim ini." << endl;
                } else {
                    insertLastPerkara(H->listPerkara, alokasiPerkara(x, T));
                    cout << "Relasi penanganan perkara berhasil ditambahkan." << endl;
                }
            }
        } else if (pilih == 2) {
            if (isEmptyHakim(LH)) {
                cout << "Daftar hakim kosong." << endl;
            } else {
                adrHakim H = LH.first;
                while (H != nullptr) {
                    cout << "Hakim: " << H->info.nama << " [" << H->info.id_hakim << "]" << endl;
                    printInfoPerkara(H->listPerkara);
                    H = H->next;
                }
            }
        } else if (pilih == 3) {
            if (isEmptyHakim(LH)) {
                cout << "Daftar hakim kosong." << endl;
            } else {
                adrHakim H = LH.first;
                while (H != nullptr) {
                    cout << "Hakim (Urutan Terbalik): " << H->info.nama << " [" << H->info.id_hakim << "]" << endl;
                    printPerkaraReverse(H->listPerkara);
                    H = H->next;
                }
            }
        } else if (pilih == 4) {
            if (isEmptyHakim(LH)) {
                cout << "Daftar hakim kosong." << endl;
            } else {
                string peran;
                cout << "Masukkan Peran Hakim (misal: Hakim_Ketua): ";
                cin >> peran;
                adrHakim H = LH.first;
                while (H != nullptr) {
                    cout << "Hakim: " << H->info.nama << " [" << H->info.id_hakim << "]" << endl;
                    printPerkaraByPeran(H->listPerkara, peran);
                    H = H->next;
                }
            }
        } else if (pilih == 5) {
            string idHakim, noPerkara;
            cout << "ID Hakim      : ";
            cin >> idHakim;
            cout << "Nomor Perkara : ";
            cin >> noPerkara;

            adrHakim H = findHakim(LH, idHakim);
            if (H == nullptr) {
                cout << "Hakim tidak ditemukan." << endl;
            } else {
                adrPerkara R = findPerkara(H->listPerkara, noPerkara);
                if (R != nullptr) {
                    cout << "Ditemukan: " << R->info.nomor_perkara
                         << " | Status: " << R->info.status_perkara
                         << " | Biaya: Rp" << R->info.biaya_perkara << endl;
                } else {
                    cout << "Perkara tidak ditemukan pada hakim tersebut." << endl;
                }
            }
        } else if (pilih == 6) {
            string idHakim, idTerdakwa;
            cout << "ID Hakim    : ";
            cin >> idHakim;
            cout << "ID Terdakwa : ";
            cin >> idTerdakwa;

            adrHakim H = findHakim(LH, idHakim);
            if (H == nullptr) {
                cout << "Hakim tidak ditemukan." << endl;
            } else {
                adrPerkara R = findPerkaraByTerdakwa(H->listPerkara, idTerdakwa);
                if (R != nullptr) {
                    cout << "Perkara ditemukan: " << R->info.nomor_perkara
                         << " | Status: " << R->info.status_perkara
                         << " | Biaya: Rp" << R->info.biaya_perkara << endl;
                } else {
                    cout << "Tidak ada perkara dengan terdakwa " << idTerdakwa << " pada hakim tersebut." << endl;
                }
            }
        } else if (pilih == 7) {
            string idHakim, status;
            cout << "ID Hakim       : ";
            cin >> idHakim;
            cout << "Status Perkara : ";
            cin >> status;

            adrHakim H = findHakim(LH, idHakim);
            if (H == nullptr) {
                cout << "Hakim tidak ditemukan." << endl;
            } else {
                adrPerkara R = findPerkaraByStatus(H->listPerkara, status);
                if (R != nullptr) {
                    cout << "Perkara pertama ditemukan: " << R->info.nomor_perkara
                         << " | Tgl Sidang: " << R->info.tanggal_sidang
                         << " | Status: " << R->info.status_perkara << endl;
                } else {
                    cout << "Tidak ada perkara dengan status " << status << " pada hakim tersebut." << endl;
                }
            }
        } else if (pilih == 8) {
            string idHakim, noPerkara;
            cout << "ID Hakim      : ";
            cin >> idHakim;
            cout << "Nomor Perkara : ";
            cin >> noPerkara;

            adrHakim H = findHakim(LH, idHakim);
            if (H == nullptr) {
                cout << "Hakim tidak ditemukan." << endl;
            } else {
                adrPerkara target = findPerkara(H->listPerkara, noPerkara);
                if (target == nullptr) {
                    cout << "Perkara tidak ditemukan." << endl;
                } else {
                    adrPerkara deleted = nullptr;
                    if (target == H->listPerkara.first) {
                        deleteFirstPerkara(H->listPerkara, deleted);
                    } else if (target == H->listPerkara.last) {
                        deleteLastPerkara(H->listPerkara, deleted);
                    } else {
                        deleteAfterPerkara(H->listPerkara, target->prev, deleted);
                    }
                    dealokasiPerkara(deleted);
                    cout << "Data perkara berhasil dihapus." << endl;
                }
            }
        } else if (pilih != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}

void menuPutusan(BST &T) {
    system("cls");
    int pilih = -1;
    while (pilih != 0) {
        cout << "\n--- MENU PUTUSAN PERSIDANGAN (BST) ---" << endl;
        cout << "1. Tambah Putusan" << endl;
        cout << "2. Tampilkan In-Order" << endl;
        cout << "3. Tampilkan Pre-Order" << endl;
        cout << "4. Tampilkan Post-Order" << endl;
        cout << "5. Cari Putusan (by Nomor Putusan)" << endl;
        cout << "6. Hapus Putusan (by Nomor Putusan)" << endl;
        cout << "7. Statistik BST (Min, Max, Height, Count)" << endl;
        cout << "0. Kembali" << endl;
        cout << "Pilih: ";
        cin >> pilih;
        system("cls");

        if (pilih == 1) {
            cout << "(Gunakan tanda _ sebagai pengganti spasi)" << endl;
            infotypePutusan x = inputDataPutusan();
            if (findPutusan(T, x.nomor_putusan) != nullptr) {
                cout << "Gagal: Nomor putusan sudah ada." << endl;
            } else {
                insertPutusan(T, alokasiPutusan(x));
                cout << "Data putusan berhasil ditambahkan ke BST." << endl;
            }
        } else if (pilih == 2) {
            if (isEmptyBST(T)) {
                cout << "BST kosong." << endl;
            } else {
                printInOrder(T.root);
            }
        } else if (pilih == 3) {
            if (isEmptyBST(T)) {
                cout << "BST kosong." << endl;
            } else {
                printPreOrder(T.root);
            }
        } else if (pilih == 4) {
            if (isEmptyBST(T)) {
                cout << "BST kosong." << endl;
            } else {
                printPostOrder(T.root);
            }
        } else if (pilih == 5) {
            string no;
            cout << "Masukkan Nomor Putusan: ";
            cin >> no;
            adrPutusan P = findPutusan(T, no);
            if (P != nullptr) {
                cout << "Ditemukan: [" << P->info.nomor_putusan << "] Perkara: " << P->info.nomor_perkara
                     << " | Keputusan: " << P->info.hasil_keputusan
                     << " (" << P->info.jenis_hukuman << ")"
                     << " | Banding: " << P->info.status_banding << endl;
            } else {
                cout << "Putusan tidak ditemukan." << endl;
            }
        } else if (pilih == 6) {
            string no;
            cout << "Masukkan Nomor Putusan yang akan dihapus: ";
            cin >> no;
            if (findPutusan(T, no) == nullptr) {
                cout << "Putusan tidak ditemukan." << endl;
            } else {
                deletePutusanByNomor(T, no);
                cout << "Putusan berhasil dihapus dari BST." << endl;
            }
        } else if (pilih == 7) {
            adrPutusan minNode = findMinPutusan(T);
            adrPutusan maxNode = findMaxPutusan(T);
            if (minNode != nullptr) {
                cout << "Nomor Putusan Terkecil : " << minNode->info.nomor_putusan << endl;
            } else {
                cout << "Nomor Putusan Terkecil : (kosong)" << endl;
            }
            if (maxNode != nullptr) {
                cout << "Nomor Putusan Terbesar : " << maxNode->info.nomor_putusan << endl;
            } else {
                cout << "Nomor Putusan Terbesar : (kosong)" << endl;
            }
            cout << "Tinggi BST             : " << heightBST(T.root) << endl;
            cout << "Jumlah Node BST        : " << countNodesBST(T.root) << endl;
        } else if (pilih != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}

void menuKhusus(ListHakim &LH, ListTerdakwa &LT, BST &T) {
    system("cls");
    int pilih = -1;
    while (pilih != 0) {
        cout << "\n--- MENU FUNGSIONAL KHUSUS (STUDI KASUS) ---" << endl;
        cout << "1. Catat Putusan & Perbarui Status/Biaya Perkara" << endl;
        cout << "2. Simpan Putusan ke BST (Nomor Unik & Acak)" << endl;
        cout << "3. Rekapitulasi Hasil Keputusan Setiap Hakim" << endl;
        cout << "4. Terdakwa dengan Jumlah Banding Terbanyak" << endl;
        cout << "0. Kembali" << endl;
        cout << "Pilih: ";
        cin >> pilih;
        system("cls");

        if (pilih == 1) {
            khusus1(LH, LT, T);
        } else if (pilih == 2) {
            khusus2(LH, LT, T);
        } else if (pilih == 3) {
            khusus3(LH, LT, T);
        } else if (pilih == 4) {
            khusus4(LH, LT, T);
        } else if (pilih != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}

void menuBonus(ListHakim &LH, ListTerdakwa &LT, BST &T) {
    system("cls");
    int pilih = -1;
    while (pilih != 0) {
        cout << "\n--- MENU FUNGSIONAL TAMBAHAN (BONUS) ---" << endl;
        cout << "1. Informasi Terdakwa & Keputusan yang Dijalani" << endl;
        cout << "2. Informasi Perkara Berdasarkan Status Persidangan" << endl;
        cout << "3. Rekapitulasi Putusan Berdasarkan Jenis Keputusan" << endl;
        cout << "0. Kembali" << endl;
        cout << "Pilih: ";
        cin >> pilih;
        system("cls");

        if (pilih == 1) {
            bonus1(LH, LT, T);
        } else if (pilih == 2) {
            bonus2(LH, LT, T);
        } else if (pilih == 3) {
            bonus3(LH, LT, T);
        } else if (pilih != 0) {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}

void menu(ListHakim &LH, ListTerdakwa &LT, BST &T) {
    system("cls");
    int pilih = -1;
    while (pilih != 0) {
        cout << "\n=============================================" << endl;
        cout << "        SISTEM PENGADILAN - ADIL.IN          " << endl;
        cout << "=============================================" << endl;
        cout << "1. Kelola Data Hakim (Parent - SLL)" << endl;
        cout << "2. Kelola Data Terdakwa (Child - SLL)" << endl;
        cout << "3. Kelola Penanganan Perkara (Relasi - DLL)" << endl;
        cout << "4. Kelola Putusan Persidangan (BST)" << endl;
        cout << "5. Fungsional Khusus (Studi Kasus)" << endl;
        cout << "6. Fungsional Tambahan (Bonus)" << endl;
        cout << "7. Tampilkan Semua Data (Cek Output Dummy)" << endl;
        cout << "0. Keluar" << endl;
        cout << "=============================================" << endl;
        cout << "Pilih menu: ";
        cin >> pilih;
        system("cls");

        if (pilih == 1) {
            menuHakim(LH);
        } else if (pilih == 2) {
            menuTerdakwa(LT, LH);
        } else if (pilih == 3) {
            menuPerkara(LH, LT);
        } else if (pilih == 4) {
            menuPutusan(T);
        } else if (pilih == 5) {
            menuKhusus(LH, LT, T);
        } else if (pilih == 6) {
            menuBonus(LH, LT, T);
        } else if (pilih == 7) {
            tampilkanSemuaData(LH, LT, T);
        } else if (pilih == 0) {
            cout << "Program selesai. Terima kasih!" << endl;
        } else {
            cout << "Pilihan tidak valid." << endl;
        }
    }
}