#include "QuanLyDatVe.h"

#include <limits>
#include "../structures/MaTranGhe.h"

static bool kiemTraChuSoDoan(const string& s, size_t batDau, size_t soLuong, int& ketQua) {
    if (batDau + soLuong > s.size())
        return false;

    int giaTri = 0;
    for (size_t i = 0; i < soLuong; ++i) {
        char c = s[batDau + i];
        if (c < '0' || c > '9')
            return false;
        giaTri = giaTri * 10 + (c - '0');
    }

    ketQua = giaTri;
    return true;
}

static bool laNamNhuan(int nam) {
    return (nam % 4 == 0 && nam % 100 != 0) || (nam % 400 == 0);
}

bool kiemTraNgayHopLe(const string& ngay) {
    // Chuan ISO YYYY-MM-DD (DL-03)
    if (ngay.size() != 10 || ngay[4] != '-' || ngay[7] != '-')
        return false;

    int nam = 0;
    int thang = 0;
    int ngayTrongThang = 0;
    if (!kiemTraChuSoDoan(ngay, 0, 4, nam) ||
        !kiemTraChuSoDoan(ngay, 5, 2, thang) ||
        !kiemTraChuSoDoan(ngay, 8, 2, ngayTrongThang)) {
        return false;
    }

    if (nam < 1 || thang < 1 || thang > 12 || ngayTrongThang < 1)
        return false;

    int soNgayToiDa[12] = { 31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };
    if (thang == 2 && laNamNhuan(nam))
        soNgayToiDa[1] = 29;

    return ngayTrongThang <= soNgayToiDa[thang - 1];
}

bool kiemTraGioHopLe(const string& gio) {
    // Chuan HH:MM (00:00..23:59) theo DL-03
    if (gio.size() != 5 || gio[2] != ':')
        return false;

    int hh = 0;
    int mm = 0;
    if (!kiemTraChuSoDoan(gio, 0, 2, hh) || !kiemTraChuSoDoan(gio, 3, 2, mm))
        return false;

    return hh >= 0 && hh <= 23 && mm >= 0 && mm <= 59;
}

bool kiemTraThoiDiemHopLe(const ThoiDiem& td) {
    return kiemTraNgayHopLe(td.ngay) && kiemTraGioHopLe(td.gio);
}

static bool kiemTraMaSuatHopLe(const string& maSuat) {
    // DL-01: SC + it nhat 3 chu so
    if (maSuat.size() < 5 || maSuat[0] != 'S' || maSuat[1] != 'C')
        return false;
    for (size_t i = 2; i < maSuat.size(); ++i) {
        if (maSuat[i] < '0' || maSuat[i] > '9')
            return false;
    }
    return true;
}

static bool kiemTraMaKhachHopLe(const string& maKhach) {
    // DL-01: KH + 3 chu so
    if (maKhach.size() != 5 || maKhach[0] != 'K' || maKhach[1] != 'H')
        return false;
    for (size_t i = 2; i < maKhach.size(); ++i) {
        if (maKhach[i] < '0' || maKhach[i] > '9')
            return false;
    }
    return true;
}

static bool kiemTraPhanTramGiam(int phanTramGiam) {
    return phanTramGiam == 0 || phanTramGiam == 5 ||
        phanTramGiam == 10 || phanTramGiam == 15;
}

bool taoBanSaoMaTranGhe(
    const KhoGheTheoSuat& khoGhe,
    const KhoPhongChieu& khoPhong,
    const SuatChieu& suat,
    MaTranGhe& maTranRa,
    string& lyDoLoi
) {
    lyDoLoi.clear();

    string maSuat = boKhoangTrangGhe(suat.maSuat);
    string maPhong = boKhoangTrangGhe(suat.maPhong);
    const PhongChieu* phong = timPhongTheoMa(khoPhong, maPhong);
    if (phong == nullptr) {
        lyDoLoi = "Khong tim thay phong chieu: " + maPhong;
        return false;
    }

    const MaTranGhe* hienCo = layMaTranGhe(khoGhe, maSuat);
    if (hienCo != nullptr) {
        if (hienCo->maPhong != phong->maPhong) {
            lyDoLoi = "Du lieu ma tran ghe khong khop phong cua suat: " + maSuat;
            return false;
        }
        maTranRa = *hienCo;
        return true;
    }

    if (!khoiTaoMaTranGhe(maTranRa, *phong)) {
        lyDoLoi = "Khong khoi tao duoc so do ghe cho phong: " + phong->maPhong;
        return false;
    }

    return true;
}

bool demGheTrong(
    const KhoGheTheoSuat& khoGhe,
    const KhoPhongChieu& khoPhong,
    const SuatChieu& suat,
    int& ketQua
) {
    MaTranGhe mt;
    string lyDoLoi;
    if (!taoBanSaoMaTranGhe(khoGhe, khoPhong, suat, mt, lyDoLoi))
        return false;

    ketQua = demGheTrong(mt);
    return true;
}

bool demGheDaBan(
    const KhoGheTheoSuat& khoGhe,
    const KhoPhongChieu& khoPhong,
    const SuatChieu& suat,
    int& ketQua
) {
    MaTranGhe mt;
    string lyDoLoi;
    if (!taoBanSaoMaTranGhe(khoGhe, khoPhong, suat, mt, lyDoLoi))
        return false;

    ketQua = demGheDaBan(mt);
    return true;
}

bool kiemTraSuatDuDieuKienDatVe(
    const SuatChieu& suat,
    const ThoiDiem& thoiDiemHienTai,
    string& lyDoLoi
) {
    lyDoLoi.clear();

    string maSuat = boKhoangTrangGhe(suat.maSuat);
    if (!kiemTraMaSuatHopLe(maSuat)) {
        lyDoLoi = "Ma suat chieu khong hop le: " + suat.maSuat;
        return false;
    }

    if (suat.giaVe < 0) {
        lyDoLoi = "Gia co ban cua suat khong duoc am.";
        return false;
    }

    if (!kiemTraThoiDiemHopLe(thoiDiemHienTai)) {
        lyDoLoi = "Thoi diem he thong khong hop le.";
        return false;
    }

    ThoiDiem batDau;
    batDau.ngay = boKhoangTrangGhe(suat.ngayChieu);
    batDau.gio = boKhoangTrangGhe(suat.gioBatDau);
    if (!kiemTraThoiDiemHopLe(batDau)) {
        lyDoLoi = "Ngay gio bat dau cua suat khong hop le.";
        return false;
    }

    if (suat.trangThai == DA_HUY) {
        lyDoLoi = "Suat chieu da bi huy, khong the dat ve.";
        return false;
    }

    if (!suat.daCongBo) {
        lyDoLoi = "Suat chieu chua duoc cong bo, khong the dat ve.";
        return false;
    }

    if (suat.trangThai != MO_BAN) {
        lyDoLoi = "Suat chieu dang dong ban, khong the dat ve.";
        return false;
    }

    // MC1-RB04 & KT-02: bat dau dung moc hien tai cung khong duoc mua
    if (batDau.khoaSoSanh() <= thoiDiemHienTai.khoaSoSanh()) {
        lyDoLoi = "Suat chieu da bat dau, khong the dat ve.";
        return false;
    }

    return true;
}

static bool tinhChiTietVe(
    const SuatChieu& suat,
    const PhongChieu& phong,
    const vector<int>& dsChiSoGhe,
    int phanTramGiam,
    vector<Ve>& dsVeRa,
    long long& tongTien,
    int& tongDiemCong,
    string& lyDoLoi
) {
    dsVeRa.clear();
    tongTien = 0;
    tongDiemCong = 0;
    lyDoLoi.clear();

    if (!kiemTraPhanTramGiam(phanTramGiam)) {
        lyDoLoi = "Phan tram giam theo hang khong hop le.";
        return false;
    }

    string maSuatChuan = boKhoangTrangGhe(suat.maSuat);
    dsVeRa.reserve(dsChiSoGhe.size());

    for (size_t i = 0; i < dsChiSoGhe.size(); ++i) {
        int chiSo = dsChiSoGhe[i];
        if (chiSo < 0 || static_cast<size_t>(chiSo) >= phong.danhSachGhe.size()) {
            lyDoLoi = "Chi so ghe vuot qua kich thuoc phong.";
            dsVeRa.clear();
            return false;
        }

        const Ghe& g = phong.danhSachGhe[static_cast<size_t>(chiSo)];
        if (g.phuThu < 0) {
            lyDoLoi = "Phu thu ghe khong duoc am: " + g.maGhe;
            dsVeRa.clear();
            return false;
        }

        long long giaGoc = static_cast<long long>(suat.giaVe) + static_cast<long long>(g.phuThu);
        if (giaGoc > numeric_limits<long long>::max() / 100LL) {
            lyDoLoi = "Gia tri tinh tien vuot qua pham vi cho phep.";
            dsVeRa.clear();
            return false;
        }

        // R2-RB04: tinh tien va lam tron xuong theo TUNG VE bang chia nguyen
        long long giaThucTra = (giaGoc * static_cast<long long>(100 - phanTramGiam)) / 100LL;
        long long diemLon = giaThucTra / static_cast<long long>(SO_TIEN_MOI_DIEM);
        if (diemLon > numeric_limits<int>::max()) {
            lyDoLoi = "Diem cong vuot qua pham vi kieu int.";
            dsVeRa.clear();
            return false;
        }

        int diemVe = static_cast<int>(diemLon);
        if (tongTien > numeric_limits<long long>::max() - giaThucTra ||
            tongDiemCong > numeric_limits<int>::max() - diemVe) {
            lyDoLoi = "Tong tien hoac tong diem vuot qua pham vi luu tru.";
            dsVeRa.clear();
            return false;
        }

        Ve v;
        v.maSuat = maSuatChuan;
        v.maGhe = g.maGhe;
        v.giaCoBan = suat.giaVe;
        v.phuThu = g.phuThu;
        v.giaThucTra = giaThucTra;
        v.diemCong = diemVe;
        v.trangThai = VE_DA_PHAT_HANH;

        dsVeRa.push_back(v);
        tongTien += giaThucTra;
        tongDiemCong += diemVe;
    }

    return true;
}

bool tinhTienTamTinh(
    const SuatChieu& suat,
    const KhoPhongChieu& khoPhong,
    const KhoGheTheoSuat& khoGhe,
    const vector<string>& dsMaGhe,
    int phanTramGiam,
    long long& tongTien,
    int& tongDiemCong,
    string& lyDoLoi
) {
    tongTien = 0;
    tongDiemCong = 0;

    if (suat.giaVe < 0) {
        lyDoLoi = "Gia co ban cua suat khong duoc am.";
        return false;
    }

    const PhongChieu* phong = timPhongTheoMa(khoPhong, suat.maPhong);
    if (phong == nullptr) {
        lyDoLoi = "Khong tim thay phong chieu: " + suat.maPhong;
        return false;
    }

    MaTranGhe mtTam;
    if (!taoBanSaoMaTranGhe(khoGhe, khoPhong, suat, mtTam, lyDoLoi))
        return false;

    vector<int> dsChiSo;
    if (!kiemTraDanhSachGheHopLe(mtTam, dsMaGhe, dsChiSo, lyDoLoi))
        return false;

    vector<Ve> dsVeTam;
    return tinhChiTietVe(suat, *phong, dsChiSo, phanTramGiam, dsVeTam, tongTien, tongDiemCong, lyDoLoi);
}

KetQuaDatVe datMuaVe(
    const YeuCauDatVe& yeuCau,
    const KhoPhongChieu& khoPhong,
    KhoGheTheoSuat& khoGhe,
    KhoDonHang& khoDon,
    KhoVe& khoVe
) {
    KetQuaDatVe kq;

    // 1. Kiem tra phien khach hang va suat chieu (R2-RB01)
    string maKhachChuan = boKhoangTrangGhe(yeuCau.maKhachHang);
    if (!kiemTraMaKhachHopLe(maKhachChuan)) {
        kq.lyDoLoi = "Khach hang chua dang nhap hoac ma khach khong hop le.";
        return kq;
    }

    if (!kiemTraSuatDuDieuKienDatVe(yeuCau.suat, yeuCau.thoiDiemHienTai, kq.lyDoLoi))
        return kq;

    string maSuatChuan = boKhoangTrangGhe(yeuCau.suat.maSuat);
    const PhongChieu* phong = timPhongTheoMa(khoPhong, yeuCau.suat.maPhong);
    if (phong == nullptr) {
        kq.lyDoLoi = "Khong tim thay phong chieu: " + yeuCau.suat.maPhong;
        return kq;
    }

    // 2. Kiem tra toan bo ghe tren ban sao tam (chua thay doi kho)
    MaTranGhe mtLamViec;
    if (!taoBanSaoMaTranGhe(khoGhe, khoPhong, yeuCau.suat, mtLamViec, kq.lyDoLoi))
        return kq;

    vector<int> dsChiSoGhe;
    if (!kiemTraDanhSachGheHopLe(mtLamViec, yeuCau.dsMaGhe, dsChiSoGhe, kq.lyDoLoi))
        return kq;

    // 3. Tinh tien va diem theo tung ve (R2-RB04)
    vector<Ve> dsVeMoi;
    long long tongTien = 0;
    int tongDiemCong = 0;
    if (!tinhChiTietVe(yeuCau.suat, *phong, dsChiSoGhe, yeuCau.phanTramGiam,
        dsVeMoi, tongTien, tongDiemCong, kq.lyDoLoi)) {
        return kq;
    }

    // 4. Kiem tra thanh toan gia lap (R2-RB06: that bai thi khong doi du lieu)
    if (!yeuCau.thanhToanThanhCong) {
        kq.lyDoLoi = "Thanh toan gia lap that bai. Khong tao don hoac ve.";
        return kq;
    }

    // 5. Kiem tra lai dieu kien ngay truoc khi chuan bi ma va ghi nhan (R2-RB05)
    if (!kiemTraSuatDuDieuKienDatVe(yeuCau.suat, yeuCau.thoiDiemHienTai, kq.lyDoLoi))
        return kq;

    for (size_t i = 0; i < dsVeMoi.size(); ++i) {
        if (daTonTaiCapSuatGhe(khoVe, maSuatChuan, dsVeMoi[i].maGhe)) {
            kq.lyDoLoi = "Ghe da co ve trong he thong: " + dsVeMoi[i].maGhe;
            return kq;
        }
    }

    // 6. Sinh ma don va ma ve tu max + 1 (tranh trung ma khi da co du lieu)
    string maDonMoi = sinhMaDonTiepTheo(khoDon);
    if (maDonMoi.empty() || timDonTheoMa(khoDon, maDonMoi) != nullptr) {
        kq.lyDoLoi = "Khong sinh duoc ma don hang duy nhat.";
        return kq;
    }

    vector<string> dsMaVeMoi;
    dsMaVeMoi.reserve(dsVeMoi.size());
    for (size_t i = 0; i < dsVeMoi.size(); ++i) {
        string maVeMoi = taoMaVeTuSoThuTu(khoVe.soThuTuLonNhat + 1 + static_cast<long long>(i));
        if (maVeMoi.empty() || timVeTheoMa(khoVe, maVeMoi) != nullptr) {
            kq.lyDoLoi = "Khong sinh duoc ma ve duy nhat.";
            return kq;
        }
        dsVeMoi[i].maVe = maVeMoi;
        dsVeMoi[i].maDon = maDonMoi;
        dsMaVeMoi.push_back(maVeMoi);
    }

    // Cap nhat ban sao ma tran ghe truoc khi ghi kho
    if (!ghiNhanDanhSachGheDaBan(mtLamViec, dsChiSoGhe)) {
        kq.lyDoLoi = "Khong cap nhat duoc trang thai ghe.";
        return kq;
    }

    DonHang donMoi;
    donMoi.maDon = maDonMoi;
    donMoi.maKhachHang = maKhachChuan;
    donMoi.maSuat = maSuatChuan;
    donMoi.ngayMua = yeuCau.thoiDiemHienTai.ngay;
    donMoi.gioMua = yeuCau.thoiDiemHienTai.gio;
    donMoi.phanTramGiam = yeuCau.phanTramGiam;
    donMoi.tongTien = tongTien;
    donMoi.tongDiemCong = tongDiemCong;
    donMoi.danhSachMaVe = dsMaVeMoi;

    // 7. Ghi nhan nguyen tu voi hoan tac neu co bat ky loi nao (R2-RB06)
    long long maxDonCu = khoDon.soThuTuLonNhat;
    long long maxVeCu = khoVe.soThuTuLonNhat;
    size_t soVeDaThem = 0;
    bool daThemDon = false;

    try {
        for (size_t i = 0; i < dsVeMoi.size(); ++i) {
            if (!themVe(khoVe, dsVeMoi[i], kq.lyDoLoi)) {
                while (soVeDaThem > 0) {
                    hoanTacVeCuoiKhiLoiGhi(khoVe, maxVeCu);
                    --soVeDaThem;
                }
                return kq;
            }
            ++soVeDaThem;
        }

        if (!themDonHang(khoDon, donMoi, kq.lyDoLoi)) {
            while (soVeDaThem > 0) {
                hoanTacVeCuoiKhiLoiGhi(khoVe, maxVeCu);
                --soVeDaThem;
            }
            return kq;
        }
        daThemDon = true;

        // Chi ghi ma tran ghe vao kho sau khi ve va don da ghi xong
        khoGhe.bangGhe[maSuatChuan] = mtLamViec;
    }
    catch (...) {
        if (daThemDon)
            hoanTacDonCuoiKhiLoiGhi(khoDon, maxDonCu);
        while (soVeDaThem > 0) {
            hoanTacVeCuoiKhiLoiGhi(khoVe, maxVeCu);
            --soVeDaThem;
        }
        kq.lyDoLoi = "Loi he thong khi ghi giao dich. Trang thai cu da duoc khoi phuc.";
        return kq;
    }

    kq.thanhCong = true;
    kq.donHang = donMoi;
    kq.danhSachVe = dsVeMoi;
    kq.tongDiemCong = tongDiemCong;
    kq.soGheTrongSau = demGheTrong(mtLamViec);
    kq.soGheDaBanSau = demGheDaBan(mtLamViec);
    return kq;
}