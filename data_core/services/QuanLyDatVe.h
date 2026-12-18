#ifndef QUANLYDATVE_H
#define QUANLYDATVE_H

#include <string>
#include <vector>
#include "../models/DonHang.h"
#include "../models/KieuDuLieu.h"
#include "../models/SuatChieu.h"
#include "../models/Ve.h"
#include "../repositories/KhoDonHang.h"
#include "../repositories/KhoGheTheoSuat.h"
#include "../repositories/KhoPhongChieu.h"
#include "../repositories/KhoVe.h"
using namespace std;

// 1. DAU VAO DAT MUA VE (Lay tu phien dang nhap va MC1, KHONG lay gia/giam tu nguoi dung)
struct YeuCauDatVe {
    string maKhachHang;
    int phanTramGiam = 0;           // 0, 5, 10 hoac 15 (chot truoc giao dich)
    SuatChieu suat;
    ThoiDiem thoiDiemHienTai;
    vector<string> dsMaGhe;
    bool thanhToanThanhCong = false;
};

// 2. KET QUA TRA VE TU TANG DSA CORE (KHONG IN TRONG CORE)
struct KetQuaDatVe {
    bool thanhCong = false;
    string lyDoLoi;
    DonHang donHang;
    vector<Ve> danhSachVe;
    int tongDiemCong = 0;
    int soGheTrongSau = 0;
    int soGheDaBanSau = 0;
};

// 3. HAM KIEM TRA NGAY/GIO CHUAN (DL-03)
bool kiemTraNgayHopLe(const string& ngay);
bool kiemTraGioHopLe(const string& gio);
bool kiemTraThoiDiemHopLe(const ThoiDiem& td);

// 4. DEM GHE & LAY SO DO HIEN TAI (CHI DOC, KHONG THAY DOI KHO)
bool demGheTrong(
    const KhoGheTheoSuat& khoGhe,
    const KhoPhongChieu& khoPhong,
    const SuatChieu& suat,
    int& ketQua
);

bool demGheDaBan(
    const KhoGheTheoSuat& khoGhe,
    const KhoPhongChieu& khoPhong,
    const SuatChieu& suat,
    int& ketQua
);

// Dung de ve so do ghe o tang giao dien (R2-RB03)
bool taoBanSaoMaTranGhe(
    const KhoGheTheoSuat& khoGhe,
    const KhoPhongChieu& khoPhong,
    const SuatChieu& suat,
    MaTranGhe& maTranRa,
    string& lyDoLoi
);

// 5. KIEM TRA DIEU KIEN SUAT VA TINH TIEN TAM TINH (R2-RB01..R2-RB04)
bool kiemTraSuatDuDieuKienDatVe(
    const SuatChieu& suat,
    const ThoiDiem& thoiDiemHienTai,
    string& lyDoLoi
);

bool tinhTienTamTinh(
    const SuatChieu& suat,
    const KhoPhongChieu& khoPhong,
    const KhoGheTheoSuat& khoGhe,
    const vector<string>& dsMaGhe,
    int phanTramGiam,
    long long& tongTien,
    int& tongDiemCong,
    string& lyDoLoi
);

// 6. DAT MUA VE NGUYEN TU (THANH CONG TAT CA HOAC KHONG GHI GI)
KetQuaDatVe datMuaVe(
    const YeuCauDatVe& yeuCau,
    const KhoPhongChieu& khoPhong,
    KhoGheTheoSuat& khoGhe,
    KhoDonHang& khoDon,
    KhoVe& khoVe
);

#endif