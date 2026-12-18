#include "KhoGheTheoSuat.h"

#include <utility>

const MaTranGhe* layMaTranGhe(const KhoGheTheoSuat& kho, const string& maSuat) {
    string maChuan = boKhoangTrangGhe(maSuat);
    unordered_map<string, MaTranGhe>::const_iterator it = kho.bangGhe.find(maChuan);
    if (it == kho.bangGhe.end())
        return nullptr;
    return &it->second;
}

bool dungLaiTrangThaiGheTuVe(
    KhoGheTheoSuat& khoGhe,
    const KhoPhongChieu& khoPhong,
    const vector<SuatChieu>& dsSuatChieu,
    const KhoVe& khoVe,
    string& lyDoLoi
) {
    lyDoLoi.clear();

    // Anh xa maSuat -> maPhong va kiem tra tham chieu phong ton tai
    unordered_map<string, string> suatSangPhong;
    for (size_t i = 0; i < dsSuatChieu.size(); ++i) {
        string maSuat = boKhoangTrangGhe(dsSuatChieu[i].maSuat);
        string maPhong = boKhoangTrangGhe(dsSuatChieu[i].maPhong);
        if (maSuat.empty()) {
            lyDoLoi = "Phat hien suat chieu co ma rong khi dung lai ghe.";
            return false;
        }
        if (suatSangPhong.find(maSuat) != suatSangPhong.end()) {
            lyDoLoi = "Trung ma suat chieu khi dung lai ghe: " + maSuat;
            return false;
        }
        if (timPhongTheoMa(khoPhong, maPhong) == nullptr) {
            lyDoLoi = "Suat " + maSuat + " tham chieu phong khong ton tai: " + maPhong;
            return false;
        }
        suatSangPhong[maSuat] = maPhong;
    }

    // Chi cap phat ma tran cho suat thuc su co ve (cap phat theo nhu cau - D3 muc 3D)
    unordered_map<string, MaTranGhe> tam;
    for (size_t i = 0; i < khoVe.danhSach.size(); ++i) {
        const Ve& v = khoVe.danhSach[i];
        string maSuat = boKhoangTrangGhe(v.maSuat);
        unordered_map<string, string>::const_iterator itSuat = suatSangPhong.find(maSuat);
        if (itSuat == suatSangPhong.end()) {
            lyDoLoi = "Ve " + v.maVe + " tham chieu suat khong ton tai: " + maSuat;
            return false;
        }

        const PhongChieu* phong = timPhongTheoMa(khoPhong, itSuat->second);
        if (phong == nullptr) {
            lyDoLoi = "Khong tim thay phong " + itSuat->second + " cho ve " + v.maVe;
            return false;
        }

        unordered_map<string, MaTranGhe>::iterator itMt = tam.find(maSuat);
        if (itMt == tam.end()) {
            MaTranGhe mtMoi;
            if (!khoiTaoMaTranGhe(mtMoi, *phong)) {
                lyDoLoi = "Khong khoi tao duoc so do ghe cho suat: " + maSuat;
                return false;
            }
            itMt = tam.insert(make_pair(maSuat, move(mtMoi))).first;
        }

        int hang = -1;
        int cot = -1;
        if (!phanTichMaGhe(v.maGhe, phong->soHang, phong->soCot, hang, cot)) {
            lyDoLoi = "Ve " + v.maVe + " co ma ghe ngoai so do phong " + phong->maPhong + ": " + v.maGhe;
            return false;
        }

        TrangThaiGhe tt = GHE_TRONG;
        if (!layTrangThaiGhe(itMt->second, hang, cot, tt)) {
            lyDoLoi = "Khong doc duoc trang thai ghe cho ve: " + v.maVe;
            return false;
        }

        if (tt == GHE_KHONG_BAN) {
            lyDoLoi = "Ve " + v.maVe + " nam o ghe khong duoc ban: " + v.maGhe;
            return false;
        }

        if (tt == GHE_DA_BAN) {
            lyDoLoi = "Trung ve tai suat " + maSuat + ", ghe " + v.maGhe;
            return false;
        }

        vector<int> chiSo(1, hang * phong->soCot + cot);
        if (!ghiNhanDanhSachGheDaBan(itMt->second, chiSo)) {
            lyDoLoi = "Khong ghi nhan duoc trang thai ghe cho ve: " + v.maVe;
            return false;
        }
    }

    khoGhe.bangGhe = move(tam);
    return true;
}