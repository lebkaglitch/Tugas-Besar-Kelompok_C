#ifndef BONUS_H_INCLUDED //Di kerjakan oleh Agung Kaleb Sasau_103012500211
#define BONUS_H_INCLUDED

#include "../../MLL-01/header/hakim.h"
#include "../../MLL-01/header/perkara.h"
#include "../../MLL-01/header/terdakwa.h"
#include "../../BST/header/keputusanBST.h"

void bonus1(ListHakim &LH, ListTerdakwa &LT, BST &T);
/* I.S. LH, LT, dan T terdefinisi
   F.S. Menampilkan informasi terdakwa beserta keputusan yang sedang dijalani */

void bonus2(ListHakim &LH, ListTerdakwa &LT, BST &T);
/* I.S. LH, LT, dan T terdefinisi
   F.S. Menampilkan informasi perkara berdasarkan status persidangan */

void bonus3(ListHakim &LH, ListTerdakwa &LT, BST &T);
/* I.S. LH, LT, dan T terdefinisi
   F.S. Menampilkan rekapitulasi putusan berdasarkan jenis keputusan */

#endif // BONUS_H_INCLUDED
