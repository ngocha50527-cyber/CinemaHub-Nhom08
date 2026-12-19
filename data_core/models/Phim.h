#ifndef CINEMAHUB_SRC_DSA_CORE_MODELS_PHIM_H
#define CINEMAHUB_SRC_DSA_CORE_MODELS_PHIM_H

#include <string>
using namespace std;

struct Phim {
    string maPhim, tenPhim, theLoai, noiDung;
    int thoiLuong;                  // Đơn vị phút
    string doTuoi, ngayKhoiChieu;
    string trangThai;               // DANG_CHIEU, SAP_CHIEU, NGUNG_CHIEU
};

#endif // CINEMAHUB_SRC_DSA_CORE_MODELS_PHIM_H
