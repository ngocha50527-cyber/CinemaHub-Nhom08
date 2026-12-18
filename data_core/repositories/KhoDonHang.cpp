#include "KhoDonHang.h"

#include <unordered_set>
#include "../structures/MaTranGhe.h"

static bool tachSoThuTuMaDon(const string& maDon, long long& soThuTu) {
    // DL-01: DH + 6 chu so (vi du: DH000001)
    if (maDon.size() != 8 || maDon[0] != 'D' || maDon[1] != 'H')
        return false;

    long long giaTri = 0;
    for (size_t i = 2; i < maDon.size(); ++i) {
        if (maDon[i] < '0' || maDon[i] > '9')
            return false;
        giaTri = giaTri * 10 + (maDon[i] - '0');
    }

    soThuTu = giaTri;
    return true;
}

static bool kiemTraMucGiam(int phanTramGiam) {
    return phanTramGiam == 0 || phanTramGiam == 5 ||
        phanTramGiam == 10 || phanTramGiam == 15;
}

bool themDonHang(KhoDonHang& kho, const DonHang& don, string& lyDoLoi) {
    lyDoLoi.clear();

    string maDonChuan = boKhoangTrangGhe(don.maDon);
    long long soThuTu = 0;
    if (!tachSoThuTuMaDon(maDonChuan, soThuTu) || soThuTu <= 0) {
        lyDoLoi = "Ma don khong dung dinh dang DHxxxxxx: " + don.maDon;
        return false;
    }

    if (kho.chiMucMaDon.find(maDonChuan) != kho.chiMucMaDon.end()) {
        lyDoLoi = "Ma don da ton tai: " + maDonChuan;
        return false;
    }

    string maKhachChuan = boKhoangTrangGhe(don.maKhachHang);
    string maSuatChuan = boKhoangTrangGhe(don.maSuat);
    if (maKhachChuan.empty() || maSuatChuan.empty()) {
        lyDoLoi = "Don hang thieu ma khach hang hoac ma suat.";
        return false;
    }

    if (!kiemTraMucGiam(don.phanTramGiam)) {
        lyDoLoi = "Muc giam gia khong hop le trong don: " + maDonChuan;
        return false;
    }

    if (don.tongTien < 0 || don.tongDiemCong < 0) {
        lyDoLoi = "Tong tien hoac diem cong khong duoc am trong don: " + maDonChuan;
        return false;
    }

    if (don.danhSachMaVe.empty()) {
        lyDoLoi = "Don hang thanh cong phai co it nhat 1 ve: " + maDonChuan;
        return false;
    }

    vector<string> dsMaVeChuan;
    dsMaVeChuan.reserve(don.danhSachMaVe.size());
    unordered_set<string> daThay;
    for (size_t i = 0; i < don.danhSachMaVe.size(); ++i) {
        string maVe = boKhoangTrangGhe(don.danhSachMaVe[i]);
        if (maVe.empty() || daThay.find(maVe) != daThay.end()) {
            lyDoLoi = "Danh sach ma ve trong don bi rong hoac trung: " + maDonChuan;
            return false;
        }
        daThay.insert(maVe);
        dsMaVeChuan.push_back(maVe);
    }

    DonHang donChuan = don;
    donChuan.maDon = maDonChuan;
    donChuan.maKhachHang = maKhachChuan;
    donChuan.maSuat = maSuatChuan;
    donChuan.danhSachMaVe = dsMaVeChuan;

    size_t viTriMoi = kho.danhSach.size();
    kho.danhSach.push_back(donChuan);
    try {
        kho.chiMucMaDon[maDonChuan] = viTriMoi;
    }
    catch (...) {
        kho.danhSach.pop_back();
        throw;
    }

    if (soThuTu > kho.soThuTuLonNhat)
        kho.soThuTuLonNhat = soThuTu;

    return true;
}

const DonHang* timDonTheoMa(const KhoDonHang& kho, const string& maDon) {
    string maChuan = boKhoangTrangGhe(maDon);
    unordered_map<string, size_t>::const_iterator it = kho.chiMucMaDon.find(maChuan);
    if (it == kho.chiMucMaDon.end())
        return nullptr;
    return &kho.danhSach[it->second];
}

string sinhMaDonTiepTheo(const KhoDonHang& kho) {
    long long tiepTheo = kho.soThuTuLonNhat + 1;
    if (tiepTheo <= 0 || tiepTheo > 999999)
        return "";

    string chuoiSo = to_string(tiepTheo);
    return "DH" + string(6 - chuoiSo.size(), '0') + chuoiSo;
}

void hoanTacDonCuoiKhiLoiGhi(KhoDonHang& kho, long long soThuTuCu) {
    if (kho.danhSach.empty())
        return;

    string maCuoi = kho.danhSach.back().maDon;
    kho.chiMucMaDon.erase(maCuoi);
    kho.danhSach.pop_back();
    kho.soThuTuLonNhat = soThuTuCu;
}