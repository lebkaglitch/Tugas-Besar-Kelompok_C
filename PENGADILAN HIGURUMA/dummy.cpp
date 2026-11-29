#include "dummy.h"

void tambahHakimDummy(ListHakim &LH, string id, string nama, string jabatan, string pengadilan) {
    infotypeHakim x;
    x.id_hakim = id;
    x.nama = nama;
    x.jabatan = jabatan;
    x.pengadilan = pengadilan;
    insertLastHakim(LH, alokasiHakim(x));
}

void tambahTerdakwaDummy(ListTerdakwa &LT, string id, string nama, string alamat) {
    infotypeTerdakwa x;
    x.id_terdakwa = id;
    x.nama = nama;
    x.alamat = alamat;
    insertLastTerdakwa(LT, alokasiTerdakwa(x));
}

void tambahPerkaraDummy(ListHakim &LH, ListTerdakwa &LT,
                        string idHakim, string idTerdakwa,
                        string noPerkara, string tglSidang,
                        string peranHakim, string statusPerkara,
                        int biayaPerkara) {
    adrHakim parent = findHakim(LH, idHakim);
    adrTerdakwa child = findTerdakwa(LT, idTerdakwa);
    if (parent != nullptr && child != nullptr) {
        infotypePerkara info;
        info.nomor_perkara = noPerkara;
        info.tanggal_sidang = tglSidang;
        info.peran_hakim = peranHakim;
        info.status_perkara = statusPerkara;
        info.biaya_perkara = biayaPerkara;
        adrPerkara node = alokasiPerkara(info, child);
        insertLastPerkara(parent->listPerkara, node);
    }
}

void tambahPutusanDummy(BST &T, string noPutusan, string noPerkara,
                        string idHakim, string idTerdakwa,
                        string tglPutusan, string hasilKeputusan,
                        string jenisHukuman, string statusBanding) {
    infotypePutusan info;
    info.nomor_putusan = noPutusan;
    info.nomor_perkara = noPerkara;
    info.id_hakim = idHakim;
    info.id_terdakwa = idTerdakwa;
    info.tanggal_putusan = tglPutusan;
    info.hasil_keputusan = hasilKeputusan;
    info.jenis_hukuman = jenisHukuman;
    info.status_banding = statusBanding;
    insertPutusan(T, alokasiPutusan(info));
}

void dummyHakim(ListHakim &LH) {
    tambahHakimDummy(LH, "HKM-001", "Hiromi_Higuruma", "Hakim_Ketua", "PN_Jakarta_Pusat");
    tambahHakimDummy(LH, "HKM-002", "Artidjo_Alkostar", "Hakim_Agung", "MA_RI");
    tambahHakimDummy(LH, "HKM-003", "Ratna_Sari_Dewi", "Hakim_Anggota", "PN_Bandung");
    tambahHakimDummy(LH, "HKM-004", "Bambang_Widjojanto", "Hakim_Ketua", "PN_Surabaya");
    tambahHakimDummy(LH, "HKM-005", "Siti_Nurhaliza", "Hakim_Anggota", "PN_Medan");
}

void dummyTerdakwa(ListTerdakwa &LT) {
    tambahTerdakwaDummy(LT, "TDW-001", "Ahmad_Subardjo", "Jakarta");
    tambahTerdakwaDummy(LT, "TDW-002", "Budi_Santoso", "Bandung");
    tambahTerdakwaDummy(LT, "TDW-003", "Citra_Kirana", "Surabaya");
    tambahTerdakwaDummy(LT, "TDW-004", "Dimas_Anggara", "Medan");
    tambahTerdakwaDummy(LT, "TDW-005", "Eka_Saputra", "Semarang");
}

void dummyPerkara(ListHakim &LH, ListTerdakwa &LT) {
    // 10 Perkara yang sudah diputus (terhubung dengan 10 node Putusan di BST)
    tambahPerkaraDummy(LH, LT, "HKM-001", "TDW-001", "PRK-001", "2026-10-01", "Hakim_Ketua", "Putus", 5000000);
    tambahPerkaraDummy(LH, LT, "HKM-001", "TDW-002", "PRK-002", "2026-10-05", "Hakim_Ketua", "Putus", 7500000);
    tambahPerkaraDummy(LH, LT, "HKM-002", "TDW-001", "PRK-003", "2026-10-10", "Hakim_Tunggal", "Putus", 10000000);
    tambahPerkaraDummy(LH, LT, "HKM-002", "TDW-003", "PRK-004", "2026-10-12", "Hakim_Ketua", "Putus", 4500000);
    tambahPerkaraDummy(LH, LT, "HKM-003", "TDW-002", "PRK-005", "2026-10-15", "Hakim_Anggota", "Putus", 3000000);
    tambahPerkaraDummy(LH, LT, "HKM-003", "TDW-004", "PRK-006", "2026-10-18", "Hakim_Ketua", "Putus", 6000000);
    tambahPerkaraDummy(LH, LT, "HKM-004", "TDW-005", "PRK-007", "2026-10-20", "Hakim_Ketua", "Putus", 8000000);
    tambahPerkaraDummy(LH, LT, "HKM-004", "TDW-001", "PRK-008", "2026-10-25", "Hakim_Anggota", "Putus", 5500000);
    tambahPerkaraDummy(LH, LT, "HKM-005", "TDW-003", "PRK-009", "2026-11-02", "Hakim_Ketua", "Putus", 4000000);
    tambahPerkaraDummy(LH, LT, "HKM-005", "TDW-004", "PRK-010", "2026-11-08", "Hakim_Tunggal", "Putus", 3500000);

    // 2 Perkara tambahan yang masih berjalan
    tambahPerkaraDummy(LH, LT, "HKM-001", "TDW-005", "PRK-011", "2026-11-20", "Hakim_Ketua", "Sidang_Lanjutan", 2500000);
    tambahPerkaraDummy(LH, LT, "HKM-003", "TDW-001", "PRK-012", "2026-11-24", "Hakim_Anggota", "Tahap_Pembuktian", 4200000);
}

void dummyPutusan(BST &T) {
    // Urutan nomor_putusan acak agar struktur BST seimbang
    tambahPutusanDummy(T, "PTS-005", "PRK-005", "HKM-003", "TDW-002", "2026-10-22", "Bersalah", "Penjara_2_Tahun", "Tidak_Banding");
    tambahPutusanDummy(T, "PTS-002", "PRK-002", "HKM-001", "TDW-002", "2026-10-12", "Bersalah", "Denda_50_Juta", "Banding");
    tambahPutusanDummy(T, "PTS-008", "PRK-008", "HKM-004", "TDW-001", "2026-11-01", "Bersalah", "Penjara_3_Tahun", "Banding");
    tambahPutusanDummy(T, "PTS-001", "PRK-001", "HKM-001", "TDW-001", "2026-10-08", "Bersalah", "Penjara_5_Tahun", "Banding");
    tambahPutusanDummy(T, "PTS-004", "PRK-004", "HKM-002", "TDW-003", "2026-10-19", "Bebas", "Bebas_Murni", "Tidak_Banding");
    tambahPutusanDummy(T, "PTS-007", "PRK-007", "HKM-004", "TDW-005", "2026-10-27", "Bersalah", "Penjara_4_Tahun", "Banding");
    tambahPutusanDummy(T, "PTS-010", "PRK-010", "HKM-005", "TDW-004", "2026-11-15", "Lepas", "Rehabilitasi", "Tidak_Banding");
    tambahPutusanDummy(T, "PTS-003", "PRK-003", "HKM-002", "TDW-001", "2026-10-17", "Bersalah", "Penjara_6_Tahun", "Banding");
    tambahPutusanDummy(T, "PTS-006", "PRK-006", "HKM-003", "TDW-004", "2026-10-25", "Bersalah", "Denda_25_Juta", "Tidak_Banding");
    tambahPutusanDummy(T, "PTS-009", "PRK-009", "HKM-005", "TDW-003", "2026-11-09", "Bersalah", "Penjara_1_Tahun", "Banding");
}