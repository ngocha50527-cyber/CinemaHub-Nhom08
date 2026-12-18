#ifndef MATRANGHE_H
#define MATRANGHE_H

#include <limits>
#include <string>
#include <vector>
#include "../models/Ghe.h"
#include "../models/PhongChieu.h"
using namespace std;

// 1. SO DO TRANG THAI GHE CUA MOT SUAT (MANG PHANG 1 CHIEU)
struct MaTranGhe {
    string maPhong;
    int soHang = 0;
    int soCot = 0;
    vector<TrangThaiGhe> trangThai;   // Chi so: hang * soCot + cot
    int soGheBanDuoc = 0;
    int soGheDaBan = 0;
};

// 2. BO KHOANG TRANG DAU/CUOI (AN TOAN VOI CHUOI UTF-8)
inline string boKhoangTrangGhe(const string& goc) {
    size_t dau = 0;
    while (dau < goc.size() &&
        (goc[dau] == ' ' || goc[dau] == '\t' || goc[dau] == '\r' || goc[dau] == '\n')) {
        ++dau;
    }

    size_t cuoi = goc.size();
    while (cuoi > dau &&
        (goc[cuoi - 1] == ' ' || goc[cuoi - 1] == '\t' || goc[cuoi - 1] == '\r' || goc[cuoi - 1] == '\n')) {
        --cuoi;
    }

    return goc.substr(dau, cuoi - dau);
}

// 3. TAO MA GHE CHUAN TU (hang, cot), VI DU (0, 2) -> "A3"
inline string taoMaGhe(int hang, int cot) {
    if (hang < 0 || hang >= 26 || cot < 0)
        return "";

    string ma;
    ma.push_back(static_cast<char>('A' + hang));
    ma += to_string(cot + 1);
    return ma;
}

// 4. PHAN TICH MA GHE CHUAN (DL-01: CHU HOA + SO COT TU 1, KHONG SO 0 DAU)
inline bool phanTichMaGhe(const string& maGhe, int soHang, int soCot, int& hang, int& cot) {
    if (soHang <= 0 || soHang > 26 || soCot <= 0)
        return false;

    string s = boKhoangTrangGhe(maGhe);
    if (s.size() < 2)
        return false;

    if (s[0] < 'A' || s[0] > 'Z')
        return false;

    int hangTam = s[0] - 'A';
    if (hangTam >= soHang)
        return false;

    if (s[1] < '1' || s[1] > '9')
        return false;

    long long cot1Base = 0;
    for (size_t i = 1; i < s.size(); ++i) {
        if (s[i] < '0' || s[i] > '9')
            return false;
        cot1Base = cot1Base * 10 + (s[i] - '0');
        if (cot1Base > soCot)
            return false;
    }

    hang = hangTam;
    cot = static_cast<int>(cot1Base - 1);
    return true;
}

// 5. KHOI TAO SO DO TRANG THAI TU CAU HINH PHONG (CHI GAN KHI HOP LE TOAN BO)
inline bool khoiTaoMaTranGhe(MaTranGhe& mt, const PhongChieu& phong) {
    if (phong.soHang <= 0 || phong.soHang > 26 || phong.soCot <= 0)
        return false;

    if (phong.soCot > numeric_limits<int>::max() / phong.soHang)
        return false;

    size_t tongViTri = static_cast<size_t>(phong.soHang) * static_cast<size_t>(phong.soCot);
    if (phong.danhSachGhe.size() != tongViTri)
        return false;

    vector<TrangThaiGhe> trangThaiTam(tongViTri, GHE_TRONG);
    vector<unsigned char> daGan(tongViTri, 0);
    int demBanDuoc = 0;

    for (size_t i = 0; i < phong.danhSachGhe.size(); ++i) {
        const Ghe& g = phong.danhSachGhe[i];
        if (g.hang < 0 || g.hang >= phong.soHang || g.cot < 0 || g.cot >= phong.soCot)
            return false;

        size_t chiSo = static_cast<size_t>(g.hang) * static_cast<size_t>(phong.soCot)
            + static_cast<size_t>(g.cot);
        if (daGan[chiSo] != 0)
            return false;
        daGan[chiSo] = 1;

        if (g.banDuoc) {
            trangThaiTam[chiSo] = GHE_TRONG;
            ++demBanDuoc;
        }
        else {
            trangThaiTam[chiSo] = GHE_KHONG_BAN;
        }
    }

    mt.maPhong = phong.maPhong;
    mt.soHang = phong.soHang;
    mt.soCot = phong.soCot;
    mt.trangThai = trangThaiTam;
    mt.soGheBanDuoc = demBanDuoc;
    mt.soGheDaBan = 0;
    return true;
}

// 6. DEM GHE TRONG / DA BAN TRONG O(1)
inline int demGheTrong(const MaTranGhe& mt) {
    return mt.soGheBanDuoc - mt.soGheDaBan;
}

inline int demGheDaBan(const MaTranGhe& mt) {
    return mt.soGheDaBan;
}

// 7. DOC TRANG THAI MOT VI TRI GHE
inline bool layTrangThaiGhe(const MaTranGhe& mt, int hang, int cot, TrangThaiGhe& ketQua) {
    if (hang < 0 || hang >= mt.soHang || cot < 0 || cot >= mt.soCot)
        return false;

    size_t chiSo = static_cast<size_t>(hang) * static_cast<size_t>(mt.soCot)
        + static_cast<size_t>(cot);
    if (chiSo >= mt.trangThai.size())
        return false;

    ketQua = mt.trangThai[chiSo];
    return true;
}

// 8. KIEM TRA TOAN BO DANH SACH GHE CHON (KHONG THAY DOI DU LIEU)
inline bool kiemTraDanhSachGheHopLe(
    const MaTranGhe& mt,
    const vector<string>& dsMaGhe,
    vector<int>& dsChiSo,
    string& lyDoLoi
) {
    dsChiSo.clear();
    lyDoLoi.clear();

    if (mt.soHang <= 0 || mt.soCot <= 0 ||
        mt.trangThai.size() != static_cast<size_t>(mt.soHang) * static_cast<size_t>(mt.soCot)) {
        lyDoLoi = "So do ghe chua duoc khoi tao hop le.";
        return false;
    }

    if (dsMaGhe.empty()) {
        lyDoLoi = "Phai chon it nhat 1 ghe.";
        return false;
    }

    if (dsMaGhe.size() > static_cast<size_t>(demGheTrong(mt))) {
        lyDoLoi = "So ghe chon vuot qua so ghe con trong.";
        return false;
    }

    vector<unsigned char> daChon(mt.trangThai.size(), 0);
    dsChiSo.reserve(dsMaGhe.size());

    for (size_t i = 0; i < dsMaGhe.size(); ++i) {
        int hang = -1;
        int cot = -1;
        if (!phanTichMaGhe(dsMaGhe[i], mt.soHang, mt.soCot, hang, cot)) {
            lyDoLoi = "Ma ghe khong hop le hoac nam ngoai so do phong: " + dsMaGhe[i];
            dsChiSo.clear();
            return false;
        }

        size_t chiSo = static_cast<size_t>(hang) * static_cast<size_t>(mt.soCot)
            + static_cast<size_t>(cot);

        if (daChon[chiSo] != 0) {
            lyDoLoi = "Ghe bi chon trung trong cung mot don: " + taoMaGhe(hang, cot);
            dsChiSo.clear();
            return false;
        }

        if (mt.trangThai[chiSo] == GHE_KHONG_BAN) {
            lyDoLoi = "Ghe khong duoc phep ban: " + taoMaGhe(hang, cot);
            dsChiSo.clear();
            return false;
        }

        if (mt.trangThai[chiSo] == GHE_DA_BAN) {
            lyDoLoi = "Ghe da co nguoi mua: " + taoMaGhe(hang, cot);
            dsChiSo.clear();
            return false;
        }

        daChon[chiSo] = 1;
        dsChiSo.push_back(static_cast<int>(chiSo));
    }

    return true;
}

// 9. GHI NHAN TOAN BO DANH SACH GHE DA BAN (CHI CAP NHAT KHI TAT CA HOP LE)
inline bool ghiNhanDanhSachGheDaBan(MaTranGhe& mt, const vector<int>& dsChiSo) {
    if (dsChiSo.empty())
        return false;

    size_t tongViTri = mt.trangThai.size();
    if (mt.soHang <= 0 || mt.soCot <= 0 ||
        tongViTri != static_cast<size_t>(mt.soHang) * static_cast<size_t>(mt.soCot)) {
        return false;
    }

    vector<unsigned char> daChon(tongViTri, 0);
    for (size_t i = 0; i < dsChiSo.size(); ++i) {
        int chiSo = dsChiSo[i];
        if (chiSo < 0 || static_cast<size_t>(chiSo) >= tongViTri)
            return false;
        if (daChon[static_cast<size_t>(chiSo)] != 0)
            return false;
        if (mt.trangThai[static_cast<size_t>(chiSo)] != GHE_TRONG)
            return false;
        daChon[static_cast<size_t>(chiSo)] = 1;
    }

    for (size_t i = 0; i < dsChiSo.size(); ++i) {
        mt.trangThai[static_cast<size_t>(dsChiSo[i])] = GHE_DA_BAN;
        ++mt.soGheDaBan;
    }

    return true;
}

#endif