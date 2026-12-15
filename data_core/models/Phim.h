#ifndef PHIM_H
#define PHIM_H

#include <string>
using namespace std;

// 1. KHAI BÁO TRẠNG THÁI PHIM

enum TrangThaiPhim {
    DANG_CHIEU,
    SAP_CHIEU,
    NGUNG_CHIEU
};

// 2. KHAI BÁO CẤU TRÚC PHIM

struct Phim {
    string maPhim;
    string tenPhim;
    string theLoai;
    string noiDung;
    int thoiLuong;
    string doTuoi;
    string ngayKhoiChieu;
    TrangThaiPhim trangThai;
};

#endif

