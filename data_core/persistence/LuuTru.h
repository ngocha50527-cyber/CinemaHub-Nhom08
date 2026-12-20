#ifndef LUUTRU_H
#define LUUTRU_H

#include <string>
#include <vector>
#include "../models/SuatChieu.h"
#include "../repositories/KhoDonHang.h"
#include "../repositories/KhoGheTheoSuat.h"
#include "../repositories/KhoPhongChieu.h"
#include "../repositories/KhoVe.h"
using namespace std;

// 1. CAC HELPER CSV DUNG CHUNG (CO THE TAI SU DUNG CHO PHIM, SUAT, KHACH HANG)
string xoaBomUtf8(const string& dong);
string boCrCuoiDong(const string& dong);
bool dongChiCoKhoangTrang(const string& dong);
bool tachDongCsv(const string& dong, vector<string>& cacCot, string& lyDoLoi);
string thoatTruongCsv(const string& giaTri);
string ghepDongCsv(const vector<string>& cacCot);

// 2. TEN 4 TAP TIN CSV THUOC PHAM VI PHONG/GHE, DON HANG, VE
inline const string TEN_FILE_PHONG_CHIEU = "phong_chieu.csv";
inline const string TEN_FILE_GHE = "ghe.csv";
inline const string TEN_FILE_DON_HANG = "don_hang.csv";
inline const string TEN_FILE_VE = "ve.csv";

// 3. GHI AN TOAN (GHI FILE TAM .tmp TRUOC, DOI TEN CO SAO LUU .bak KHI LOI)
bool ghiDuLieuDatVeCsv(
    const string& thuMuc,
    const KhoPhongChieu& khoPhong,
    const KhoDonHang& khoDon,
    const KhoVe& khoVe,
    string& lyDoLoi
);

// 4. NAP VA DOI SOAT CHEN VUNG TAM (CHI CAP NHAT KHO CHINH KHI TAT CA HOP LE)
bool docDuLieuDatVeCsv(
    const string& thuMuc,
    const vector<SuatChieu>& dsSuatChieu,
    KhoPhongChieu& khoPhong,
    KhoGheTheoSuat& khoGhe,
    KhoDonHang& khoDon,
    KhoVe& khoVe,
    string& lyDoLoi
);

#endif