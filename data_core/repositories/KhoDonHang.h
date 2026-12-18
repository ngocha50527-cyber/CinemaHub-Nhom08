#ifndef KHODONHANG_H
#define KHODONHANG_H

#include <string>
#include <unordered_map>
#include <vector>
#include "../models/DonHang.h"
using namespace std;

// KHO DON HANG THANH CONG (KHONG LUU DON THAT BAI)
struct KhoDonHang {
    vector<DonHang> danhSach;
    unordered_map<string, size_t> chiMucMaDon;
    long long soThuTuLonNhat = 0;   // Sinh ma DHxxxxxx tu max + 1 (R2-RB05)
};

bool themDonHang(KhoDonHang& kho, const DonHang& don, string& lyDoLoi);
const DonHang* timDonTheoMa(const KhoDonHang& kho, const string& maDon);
string sinhMaDonTiepTheo(const KhoDonHang& kho);
// Chi dung noi bo de hoan tac khi ghi giao dich that bai (R2-RB06), KHONG dung de huy ve
void hoanTacDonCuoiKhiLoiGhi(KhoDonHang& kho, long long soThuTuCu);

#endif