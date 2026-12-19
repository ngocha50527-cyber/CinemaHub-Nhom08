#ifndef CINEMAHUB_SRC_DSA_CORE_MODELS_SUATCHIEU_H
#define CINEMAHUB_SRC_DSA_CORE_MODELS_SUATCHIEU_H

#include <string>
using namespace std;

struct SuatChieu {
    string maSuat, maPhim, maPhong;
    string ngayChieu, gioBatDau;
    string ngayKetThuc, gioKetThuc; // Có thể kết thúc vào ngày kế tiếp
    int giaVe;
    bool daCongBo;
    string trangThai;               // MO_BAN, DONG_BAN, DA_HUY
};

#endif // CINEMAHUB_SRC_DSA_CORE_MODELS_SUATCHIEU_H
