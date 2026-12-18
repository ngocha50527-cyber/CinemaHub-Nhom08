#include "DuLieuDatVe.h"

#include <utility>
#include "../models/Ghe.h"
#include "../models/KieuDuLieu.h"
#include "../structures/MaTranGhe.h"

static PhongChieu taoPhongMau(const string& maPhong, int soHang, int soCot) {
    PhongChieu p;
    p.maPhong = maPhong;
    p.soHang = soHang;
    p.soCot = soCot;
    p.danhSachGhe.reserve(static_cast<size_t>(soHang) * static_cast<size_t>(soCot));

    for (int h = 0; h < soHang; ++h) {
        for (int c = 0; c < soCot; ++c) {
            Ghe g;
            g.maGhe = taoMaGhe(h, c);
            g.hang = h;
            g.cot = c;
            // Muc 7.3: hang cuoi la VIP (+20.000), ghe cuoi hang A khong ban duoc
            g.loaiGhe = (h == soHang - 1) ? GHE_VIP : GHE_THUONG;
            g.phuThu = (g.loaiGhe == GHE_VIP) ? PHU_THU_GHE_VIP : 0;
            g.banDuoc = !(h == 0 && c == soCot - 1);
            p.danhSachGhe.push_back(g);
        }
    }

    return p;
}

static SuatChieu taoSuat(
    const string& maSuat,
    const string& maPhim,
    const string& maPhong,
    const string& ngayChieu,
    const string& gioBatDau,
    const string& ngayKetThuc,
    const string& gioKetThuc,
    int giaVe
) {
    SuatChieu sc;
    sc.maSuat = maSuat;
    sc.maPhim = maPhim;
    sc.maPhong = maPhong;
    sc.ngayChieu = ngayChieu;
    sc.gioBatDau = gioBatDau;
    sc.ngayKetThuc = ngayKetThuc;
    sc.gioKetThuc = gioKetThuc;
    sc.giaVe = giaVe;
    sc.daCongBo = true;
    sc.trangThai = MO_BAN;
    return sc;
}

static Ve taoVeMau(
    const string& maVe,
    const string& maDon,
    const string& maSuat,
    const string& maGhe,
    int giaCoBan,
    int phuThu,
    long long giaThucTra,
    int diemCong
) {
    Ve v;
    v.maVe = maVe;
    v.maDon = maDon;
    v.maSuat = maSuat;
    v.maGhe = maGhe;
    v.giaCoBan = giaCoBan;
    v.phuThu = phuThu;
    v.giaThucTra = giaThucTra;
    v.diemCong = diemCong;
    v.trangThai = VE_DA_PHAT_HANH;
    return v;
}

static DonHang taoDonMau(
    const string& maDon,
    const string& maKhach,
    const string& maSuat,
    const string& ngayMua,
    const string& gioMua,
    int phanTramGiam,
    long long tongTien,
    int tongDiemCong,
    const vector<string>& dsMaVe
) {
    DonHang d;
    d.maDon = maDon;
    d.maKhachHang = maKhach;
    d.maSuat = maSuat;
    d.ngayMua = ngayMua;
    d.gioMua = gioMua;
    d.phanTramGiam = phanTramGiam;
    d.tongTien = tongTien;
    d.tongDiemCong = tongDiemCong;
    d.danhSachMaVe = dsMaVe;
    return d;
}

vector<SuatChieu> laySuatChieuMauDatVe() {
    // 8 suat trich tu muc 7.4.1 (6 suat co ve mau + SC003, SC007 de test suat chua co ve)
    return {
        taoSuat("SC001", "P001", "R02", "2026-12-05", "18:00", "2026-12-05", "19:45", 75000),
        taoSuat("SC002", "P002", "R01", "2026-12-05", "09:30", "2026-12-05", "11:30", 75000),
        taoSuat("SC003", "P003", "R02", "2026-12-05", "20:30", "2026-12-05", "23:30", 90000),
        taoSuat("SC006", "P003", "R03", "2026-12-05", "18:00", "2026-12-05", "21:00", 90000),
        taoSuat("SC007", "P002", "R01", "2026-12-05", "22:00", "2026-12-06", "00:00", 75000),
        taoSuat("SC008", "P004", "R01", "2026-12-05", "12:00", "2026-12-05", "13:55", 75000),
        taoSuat("SC009", "P005", "R01", "2026-12-05", "14:30", "2026-12-05", "16:10", 75000),
        taoSuat("SC013", "P009", "R03", "2026-12-05", "09:30", "2026-12-05", "11:20", 65000)
    };
}

bool khoiTaoDuLieuDatVeMau(
    const vector<SuatChieu>& dsSuatChieu,
    KhoPhongChieu& khoPhong,
    KhoGheTheoSuat& khoGhe,
    KhoDonHang& khoDon,
    KhoVe& khoVe,
    string& lyDoLoi
) {
    lyDoLoi.clear();

    KhoPhongChieu tamPhong;
    KhoGheTheoSuat tamGhe;
    KhoDonHang tamDon;
    KhoVe tamVe;

    // 1. 6 phong chieu theo muc 7.3
    vector<PhongChieu> dsPhong = {
        taoPhongMau("R01", 6, 8),
        taoPhongMau("R02", 3, 6),
        taoPhongMau("R03", 6, 10),
        taoPhongMau("R04", 5, 8),
        taoPhongMau("R05", 5, 10),
        taoPhongMau("R06", 4, 8)
    };

    for (size_t i = 0; i < dsPhong.size(); ++i) {
        if (!themPhongChieu(tamPhong, dsPhong[i], lyDoLoi))
            return false;
    }

    // 2. 14 ve dien tu theo muc 7.6
    vector<Ve> dsVe = {
        taoVeMau("V000001", "DH000001", "SC002", "A1", 75000, 0, 75000, 7),
        taoVeMau("V000002", "DH000002", "SC001", "A2", 75000, 0, 75000, 7),
        taoVeMau("V000003", "DH000003", "SC001", "B3", 75000, 0, 71250, 7),
        taoVeMau("V000004", "DH000003", "SC001", "B4", 75000, 0, 71250, 7),
        taoVeMau("V000005", "DH000004", "SC001", "C5", 75000, 20000, 85500, 8),
        taoVeMau("V000006", "DH000005", "SC006", "E3", 90000, 0, 90000, 9),
        taoVeMau("V000007", "DH000005", "SC006", "E4", 90000, 0, 90000, 9),
        taoVeMau("V000008", "DH000006", "SC008", "F1", 75000, 20000, 80750, 8),
        taoVeMau("V000009", "DH000006", "SC008", "F2", 75000, 20000, 80750, 8),
        taoVeMau("V000010", "DH000007", "SC009", "B1", 75000, 0, 71250, 7),
        taoVeMau("V000011", "DH000007", "SC009", "B2", 75000, 0, 71250, 7),
        taoVeMau("V000012", "DH000008", "SC013", "A1", 65000, 0, 61750, 6),
        taoVeMau("V000013", "DH000008", "SC013", "A2", 65000, 0, 61750, 6),
        taoVeMau("V000014", "DH000008", "SC013", "A3", 65000, 0, 61750, 6)
    };

    for (size_t i = 0; i < dsVe.size(); ++i) {
        if (!themVe(tamVe, dsVe[i], lyDoLoi))
            return false;
    }

    // 3. 8 don hang thanh cong theo muc 7.6 (phanTramGiam = muc giam truoc giao dich)
    vector<DonHang> dsDon = {
        taoDonMau("DH000001", "KH001", "SC002", "2026-12-03", "09:00", 0, 75000, 7,{ "V000001" }),
        taoDonMau("DH000002", "KH002", "SC001", "2026-12-03", "10:00", 0, 75000, 7,{ "V000002" }),
        taoDonMau("DH000003", "KH003", "SC001", "2026-12-03", "11:00", 5, 142500, 14,{ "V000003", "V000004" }),
        taoDonMau("DH000004", "KH004", "SC001", "2026-12-03", "12:00", 10, 85500, 8,{ "V000005" }),
        taoDonMau("DH000005", "KH001", "SC006", "2026-12-04", "09:00", 0, 180000, 18,{ "V000006", "V000007" }),
        taoDonMau("DH000006", "KH005", "SC008", "2026-12-04", "10:00", 15, 161500, 16,{ "V000008", "V000009" }),
        taoDonMau("DH000007", "KH002", "SC009", "2026-12-04", "11:00", 5, 142500, 14,{ "V000010", "V000011" }),
        taoDonMau("DH000008", "KH003", "SC013", "2026-12-04", "12:00", 5, 185250, 18,{ "V000012", "V000013", "V000014" })
    };

    for (size_t i = 0; i < dsDon.size(); ++i) {
        if (!themDonHang(tamDon, dsDon[i], lyDoLoi))
            return false;
    }

    // 4. Doi soat tong tien, diem va tham chieu don-ve (DL-04, DL-07)
    size_t tongVeLienKet = 0;
    for (size_t i = 0; i < tamDon.danhSach.size(); ++i) {
        const DonHang& d = tamDon.danhSach[i];
        long long tongTienKiem = 0;
        int tongDiemKiem = 0;

        for (size_t j = 0; j < d.danhSachMaVe.size(); ++j) {
            const Ve* v = timVeTheoMa(tamVe, d.danhSachMaVe[j]);
            if (v == nullptr) {
                lyDoLoi = "Don " + d.maDon + " tham chieu ve khong ton tai: " + d.danhSachMaVe[j];
                return false;
            }
            if (v->maDon != d.maDon || v->maSuat != d.maSuat) {
                lyDoLoi = "Ve " + v->maVe + " khong khop don hoac suat cua " + d.maDon;
                return false;
            }
            tongTienKiem += v->giaThucTra;
            tongDiemKiem += v->diemCong;
            ++tongVeLienKet;
        }

        if (tongTienKiem != d.tongTien || tongDiemKiem != d.tongDiemCong) {
            lyDoLoi = "Tong tien hoac tong diem cua don " + d.maDon + " khong khop cac ve.";
            return false;
        }
    }

    if (tongVeLienKet != tamVe.danhSach.size()) {
        lyDoLoi = "Co ve khong thuoc don hang nao trong du lieu mau.";
        return false;
    }

    // 5. Dung lai trang thai ghe tu ve tren vung tam (DL-05)
    if (!dungLaiTrangThaiGheTuVe(tamGhe, tamPhong, dsSuatChieu, tamVe, lyDoLoi))
        return false;

    // 6. Chi thay the kho chinh sau khi moi kiem tra da hop le
    khoPhong = move(tamPhong);
    khoGhe = move(tamGhe);
    khoDon = move(tamDon);
    khoVe = move(tamVe);
    return true;
}