#ifndef DULIEUPHIM_H
#define DULIEUPHIM_H

#include <vector>

#include "../dsa_core/models/Phim.h"
#include "../dsa_core/models/SuatChieu.h"

using namespace std;

// 1. Khởi tạo danh sách phim
bool khoiTaoDanhSachPhim(
    vector<Phim>& danhSachPhim
);

// 2. Khởi tạo danh sách suất chiếu
bool khoiTaoLichChieu(
    vector<SuatChieu>& danhSachSuatChieu
);

#endif
