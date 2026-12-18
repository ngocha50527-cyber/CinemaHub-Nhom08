#ifndef DULIEUDATVE_H
#define DULIEUDATVE_H

#include <string>
#include <vector>
#include "../models/SuatChieu.h"
#include "../repositories/KhoDonHang.h"
#include "../repositories/KhoGheTheoSuat.h"
#include "../repositories/KhoPhongChieu.h"
#include "../repositories/KhoVe.h"
using namespace std;

// Danh sach suat chieu mau (trich muc 7.4.1) dung khi chay doc lap chua ghep Ha
vector<SuatChieu> laySuatChieuMauDatVe();

// Khoi tao 6 phong, 8 don, 14 ve va dung lai trang thai ghe tu ve (DL-05, DL-07)
bool khoiTaoDuLieuDatVeMau(
    const vector<SuatChieu>& dsSuatChieu,
    KhoPhongChieu& khoPhong,
    KhoGheTheoSuat& khoGhe,
    KhoDonHang& khoDon,
    KhoVe& khoVe,
    string& lyDoLoi
);

#endif