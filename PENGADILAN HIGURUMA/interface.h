#ifndef INTERFACE_H_INCLUDED
#define INTERFACE_H_INCLUDED

#include "MLL-01/header/hakim.h"
#include "MLL-01/header/perkara.h"
#include "MLL-01/header/terdakwa.h"
#include "BST/header/keputusanBST.h"
#include "Khusus/header/khusus.h"
#include "Bonus/header/bonus.h"

void menu(ListHakim &LH, ListTerdakwa &LT, BST &T);
/* I.S. LH, LT, dan T terdefinisi
   F.S. menampilkan menu utama dan menjalankan pilihan pengguna hingga keluar */

void menuHakim(ListHakim &LH);
/* I.S. LH terdefinisi
   F.S. menjalankan operasi fungsional umum pada list Hakim (Parent - SLL) */

void menuTerdakwa(ListTerdakwa &LT, ListHakim LH);
/* I.S. LT dan LH terdefinisi
   F.S. menjalankan operasi fungsional umum pada list Terdakwa (Child - SLL) */

void menuPerkara(ListHakim &LH, ListTerdakwa LT);
/* I.S. LH dan LT terdefinisi
   F.S. menjalankan operasi fungsional umum pada list Perkara (Relasi - DLL) */

void menuPutusan(BST &T);
/* I.S. T terdefinisi
   F.S. menjalankan operasi fungsional umum pada BST Putusan Persidangan */

void menuKhusus(ListHakim &LH, ListTerdakwa &LT, BST &T);
/* I.S. LH, LT, dan T terdefinisi
   F.S. menjalankan menu fungsional khusus studi kasus Pengadilan */

void menuBonus(ListHakim &LH, ListTerdakwa &LT, BST &T);
/* I.S. LH, LT, dan T terdefinisi
   F.S. menjalankan menu fungsional tambahan (bonus/saran) */

void tampilkanSemuaData(ListHakim LH, ListTerdakwa LT, BST T);
/* I.S. LH, LT, dan T terdefinisi
   F.S. menampilkan ringkasan seluruh data Hakim, Terdakwa, Perkara, dan Putusan BST */

#endif // INTERFACE_H_INCLUDED