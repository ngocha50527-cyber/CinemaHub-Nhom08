#ifndef SUATCHIEU_H
#define SUATCHIEU_H

#include <string>
using namespace std;

// 1. KHAI BÁO TRẠNG THÁI SUẤT CHIẾU
enum TrangThaiSuatChieu {
    MO_BAN,
    DONG_BAN,
    DA_HUY
};

// 2. KHAI BÁO CẤU TRÚC SUẤT CHIẾU
struct SuatChieu {
    string maSuat;
    string maPhim;
    string maPhong;

    string ngayChieu;
    string gioBatDau;
    string ngayKetThuc;
    string gioKetThuc;

    int giaVe;
    bool daCongBo;
    TrangThaiSuatChieu trangThai;
};

#endif

