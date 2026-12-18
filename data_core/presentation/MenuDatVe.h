#ifndef MENUDATVE_H
#define MENUDATVE_H

#include <string>
#include "../models/KieuDuLieu.h"
#include "../models/SuatChieu.h"
#include "../repositories/KhoDonHang.h"
#include "../repositories/KhoGheTheoSuat.h"
#include "../repositories/KhoPhongChieu.h"
#include "../repositories/KhoVe.h"
#include "../services/QuanLyDatVe.h"
using namespace std;

// Giao dien chon ghe va thanh toan gia lap (chi nhap/xuat, khong chua nghiep vu)
KetQuaDatVe chayMenuDatVe(
    const SuatChieu& suat,
    const string& tenPhim,
    const string& maKhachHang,
    int phanTramGiam,
    const ThoiDiem& thoiDiemHienTai,
    const KhoPhongChieu& khoPhong,
    KhoGheTheoSuat& khoGhe,
    KhoDonHang& khoDon,
    KhoVe& khoVe
);

#endif