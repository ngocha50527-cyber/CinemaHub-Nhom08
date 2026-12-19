#ifndef CINEMAHUB_SRC_DSA_CORE_STRUCTURES_BANGBAM_H
#define CINEMAHUB_SRC_DSA_CORE_STRUCTURES_BANGBAM_H

#include "dsa_core/models/SuatChieu.h"
#include <iostream>
#include <string>
#include <vector>

using namespace std;

struct BangBam
{
    // Cac thanh phan cua bang bam
    vector<int> dau;
    vector<int> ke;
    int chuoiDaiNhat = 0;

    // Ham bam
    int ngan(const string &ma) const;

    // Tim kiem suat chieu theo ma
    int tim(const SuatChieu ds[], const string &ma) const;

    // Xay dung bang bam
    bool dung(const SuatChieu ds[], int n,
              string &loi, int soNgan = 0);

    // Tinh he so tai
    double heSoTai() const;
};

#endif
