#include "KhoPhongChieu.h"

#include "../models/KieuDuLieu.h"
#include "../structures/MaTranGhe.h"

static bool kiemTraMaPhongHopLe(const string& maPhong) {
    // DL-01: R + 2 chu so (vi du: R01..R06)
    if (maPhong.size() != 3 || maPhong[0] != 'R')
        return false;
    return (maPhong[1] >= '0' && maPhong[1] <= '9') &&
        (maPhong[2] >= '0' && maPhong[2] <= '9');
}

bool themPhongChieu(KhoPhongChieu& kho, const PhongChieu& phong, string& lyDoLoi) {
    lyDoLoi.clear();

    string maChuan = boKhoangTrangGhe(phong.maPhong);
    if (!kiemTraMaPhongHopLe(maChuan)) {
        lyDoLoi = "Ma phong khong dung dinh dang Rxx: " + phong.maPhong;
        return false;
    }

    if (kho.chiMucMaPhong.find(maChuan) != kho.chiMucMaPhong.end()) {
        lyDoLoi = "Ma phong da ton tai: " + maChuan;
        return false;
    }

    MaTranGhe mtKiemTra;
    if (!khoiTaoMaTranGhe(mtKiemTra, phong)) {
        lyDoLoi = "Cau hinh so do ghe cua phong khong hop le: " + maChuan;
        return false;
    }

    // Chuan hoa danhSachGhe theo dung thu tu phang: hang * soCot + cot
    size_t tongViTri = static_cast<size_t>(phong.soHang) * static_cast<size_t>(phong.soCot);
    PhongChieu phongChuan;
    phongChuan.maPhong = maChuan;
    phongChuan.soHang = phong.soHang;
    phongChuan.soCot = phong.soCot;
    phongChuan.danhSachGhe.resize(tongViTri);

    for (size_t i = 0; i < phong.danhSachGhe.size(); ++i) {
        Ghe g = phong.danhSachGhe[i];
        string maGheKyVong = taoMaGhe(g.hang, g.cot);
        if (boKhoangTrangGhe(g.maGhe) != maGheKyVong) {
            lyDoLoi = "Ma ghe khong khop toa do (" + to_string(g.hang) + ", " +
                to_string(g.cot) + "): " + g.maGhe;
            return false;
        }

        // DL-02 & muc 6.1: ghe VIP phu thu 20.000, ghe thuong phu thu 0
        if (g.loaiGhe == GHE_VIP && g.phuThu != PHU_THU_GHE_VIP) {
            lyDoLoi = "Phu thu ghe VIP khong dung quy dinh tai ghe: " + maGheKyVong;
            return false;
        }
        if (g.loaiGhe == GHE_THUONG && g.phuThu != 0) {
            lyDoLoi = "Phu thu ghe thuong phai bang 0 tai ghe: " + maGheKyVong;
            return false;
        }

        g.maGhe = maGheKyVong;
        size_t chiSo = static_cast<size_t>(g.hang) * static_cast<size_t>(phong.soCot) +
            static_cast<size_t>(g.cot);
        phongChuan.danhSachGhe[chiSo] = g;
    }

    size_t viTriMoi = kho.danhSach.size();
    kho.danhSach.push_back(phongChuan);
    try {
        kho.chiMucMaPhong[maChuan] = viTriMoi;
    }
    catch (...) {
        kho.danhSach.pop_back();
        throw;
    }

    return true;
}

const PhongChieu* timPhongTheoMa(const KhoPhongChieu& kho, const string& maPhong) {
    string maChuan = boKhoangTrangGhe(maPhong);
    unordered_map<string, size_t>::const_iterator it = kho.chiMucMaPhong.find(maChuan);
    if (it == kho.chiMucMaPhong.end())
        return nullptr;
    return &kho.danhSach[it->second];
}