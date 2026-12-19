#ifndef CINEMAHUB_SRC_DSA_CORE_STRUCTURES_BANGBAM_H
#define CINEMAHUB_SRC_DSA_CORE_STRUCTURES_BANGBAM_H

#include "dsa_core/models/SuatChieu.h"
#include <vector>
using namespace std;

// Mỗi nút chính là vị trí của suất trong kho. -1 kết thúc chuỗi đụng độ.
struct BangBam {
    vector<int> dau, ke;
    int chuoiDaiNhat = 0;

    int ngan(const string &ma) const;
    int tim(const SuatChieu ds[], const string &ma) const;
    bool dung(const SuatChieu ds[], int n, string &loi, int soNgan = 0);
    double heSoTai() const;
};

#endif // CINEMAHUB_SRC_DSA_CORE_STRUCTURES_BANGBAM_H
