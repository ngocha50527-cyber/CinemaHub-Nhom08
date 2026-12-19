#ifndef CINEMAHUB_SRC_DSA_CORE_ALGORITHMS_SEARCH_TIMKIEMTUANTU_H
#define CINEMAHUB_SRC_DSA_CORE_ALGORITHMS_SEARCH_TIMKIEMTUANTU_H

#include "dsa_core/algorithms/Sort/SapXepLichChieu.h"
using namespace std;

// Hai cách làm trực tiếp để kiểm tra bảng băm MC1 và chỉ mục thời gian MC2.
inline int timTuanTuTheoMa(const SuatChieu ds[], int n, const string &ma) {
    for (int i = 0; i < n; i++)
        if (ds[i].maSuat == ma) return i;
    return -1;
}

inline int locTuanTu(const SuatChieu ds[], int n, const string &hienTai, const string &ngay,
                     const string &tu, const string &den, const string &maPhim, int ketQua[]) {
    int dem = 0;
    for (int i = 0; i < n; i++) {
        const SuatChieu &s = ds[i];
        if (s.ngayChieu == ngay && s.gioBatDau >= tu && s.gioBatDau < den &&
            s.daCongBo && s.trangThai != "DA_HUY" &&
            s.ngayChieu + " " + s.gioBatDau > hienTai &&
            (maPhim.empty() || maPhim == s.maPhim)) {
            ketQua[dem++] = i;
        }
    }
    sapXepLichChieu(ds, ketQua, dem);
    return dem;
}

#endif // CINEMAHUB_SRC_DSA_CORE_ALGORITHMS_SEARCH_TIMKIEMTUANTU_H
