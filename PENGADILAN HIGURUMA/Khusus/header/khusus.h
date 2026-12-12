#ifndef KHUSUS_H_INCLUDED //Di kerjakan oleh Muhammad Panji Adirangga_103012500229
#define KHUSUS_H_INCLUDED

#include "../../MLL-01/header/hakim.h"
#include "../../MLL-01/header/perkara.h"
#include "../../MLL-01/header/terdakwa.h"
#include "../../BST/header/keputusanBST.h"

void khusus1(ListHakim &LH, ListTerdakwa &LT, BST &T);
/* I.S. LH, LT, dan T terdefinisi
   F.S. Mencatat putusan persidangan berdasarkan perkara yang ditangani hakim
        dan terdakwa serta memperbarui status dan biaya perkara */

void khusus2(ListHakim &LH, ListTerdakwa &LT, BST &T);
/* I.S. LH, LT, dan T terdefinisi
   F.S. Menyimpan putusan persidangan ke BST berdasarkan nomor putusan (unik dan acak) */

void khusus3(ListHakim &LH, ListTerdakwa &LT, BST &T);
/* I.S. LH, LT, dan T terdefinisi
   F.S. Menampilkan informasi setiap hakim beserta rekapitulasi hasil keputusannya */

void khusus4(ListHakim &LH, ListTerdakwa &LT, BST &T);
/* I.S. LH, LT, dan T terdefinisi
   F.S. Menampilkan informasi terdakwa dengan jumlah banding terbanyak */

#endif // KHUSUS_H_INCLUDED
