#ifndef CINEMAHUB_SRC_DSA_CORE_REPOSITORIES_KHOSUATCHIEU_H
#define CINEMAHUB_SRC_DSA_CORE_REPOSITORIES_KHOSUATCHIEU_H

#include "dsa_core/repositories/DuLieu.h"
using namespace std;

bool taoChiMuc(const SuatChieu ds[], int n, BangBam &theoMa, vector<int> &theoGio, string &loi);
bool taoChiMuc(DuLieu &dl, string &loi);
int viTriSuat(const DuLieu &dl, const string &ma);
int locSuat(const SuatChieu ds[], const int theoGio[], int n, const string &hienTai,
            const string &ngay, const string &tu, const string &den, const string &maPhim,
            int ketQua[]);

#endif // CINEMAHUB_SRC_DSA_CORE_REPOSITORIES_KHOSUATCHIEU_H
