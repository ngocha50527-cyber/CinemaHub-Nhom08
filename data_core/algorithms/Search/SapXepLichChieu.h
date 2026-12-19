#ifndef CINEMAHUB_SRC_DSA_CORE_ALGORITHMS_SORT_SAPXEPLICHCHIEU_H
#define CINEMAHUB_SRC_DSA_CORE_ALGORITHMS_SORT_SAPXEPLICHCHIEU_H

#include "dsa_core/models/SuatChieu.h"
#include <algorithm>
using namespace std;

// Nếu giờ trùng nhau, dùng mã suất để phân biệt hai suất.
inline bool chieuTruoc(const SuatChieu &a, const SuatChieu &b) {
    if (a.ngayChieu != b.ngayChieu) return a.ngayChieu < b.ngayChieu;
    if (a.gioBatDau != b.gioBatDau) return a.gioBatDau < b.gioBatDau;
    return a.maSuat < b.maSuat;
}

// Chỉ sắp các vị trí để ghế và vé vẫn trỏ đúng suất.
inline void sapXepLichChieu(const SuatChieu ds[], int viTri[], int n) {
    if (n < 2) return;
    sort(viTri, viTri + n, [ds](int a, int b) { return chieuTruoc(ds[a], ds[b]); });
}

#endif // CINEMAHUB_SRC_DSA_CORE_ALGORITHMS_SORT_SAPXEPLICHCHIEU_H
