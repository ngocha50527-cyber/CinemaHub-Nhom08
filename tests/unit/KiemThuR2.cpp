#include <iostream>
#include <string>
#include <vector>

#include "../../data_core/models/KieuDuLieu.h"
#include "../../data_core/models/SuatChieu.h"
#include "../../data_core/persistence/DuLieuDatVe.h"
#include "../../data_core/presentation/MenuDatVe.h"
#include "../../data_core/repositories/KhoDonHang.h"
#include "../../data_core/repositories/KhoGheTheoSuat.h"
#include "../../data_core/repositories/KhoPhongChieu.h"
#include "../../data_core/repositories/KhoVe.h"
#include "../../data_core/services/QuanLyDatVe.h"
#include "../../data_core/structures/MaTranGhe.h"

using namespace std;

// STUB TAM THOI THAY CHO HAM CUA TOAN (chua ghep KhachHang.h)
static int layMucGiamGiaStub(int diemTichLuy) {
    if (diemTichLuy >= 1000) return 15;
    if (diemTichLuy >= 500)  return 10;
    if (diemTichLuy >= 100)  return 5;
    return 0;
}

static long long tinhTongDoanhThu(const KhoDonHang& khoDon) {
    long long tong = 0;
    for (size_t i = 0; i < khoDon.danhSach.size(); ++i) {
        tong += khoDon.danhSach[i].tongTien;
    }
    return tong;
}

static const SuatChieu* timSuatTrongDanhSach(const vector<SuatChieu>& ds, const string& maSuat) {
    for (size_t i = 0; i < ds.size(); ++i) {
        if (ds[i].maSuat == maSuat)
            return &ds[i];
    }
    return nullptr;
}

static void inKetQuaCa(const string& maCa, bool dat, const string& ghiChu, int& soDat, int& tongCa) {
    ++tongCa;
    if (dat)
        ++soDat;
    cout << (dat ? "[DAT]       " : "[KHONG DAT] ") << maCa << " - " << ghiChu << "\n";
}

int main() {
    cout << "=================================================================\n";
    cout << "  KIEM THU TU DONG MODULE R2 (QUAN LY GHE & DAT VE) - NHOM 08\n";
    cout << "  Moc thoi gian gia lap: 08:00 05/12/2026 (UTC+7)\n";
    cout << "=================================================================\n\n";

    const vector<SuatChieu> dsSuat = laySuatChieuMauDatVe();
    const SuatChieu* sc001 = timSuatTrongDanhSach(dsSuat, "SC001");
    const SuatChieu* sc003 = timSuatTrongDanhSach(dsSuat, "SC003");
    ThoiDiem mocGoc; // 2026-12-05 08:00

    int soDat = 0;
    int tongCa = 0;
    string loi;

    // 1. KT-01: Khoi tao bo mau goc
    {
        KhoPhongChieu kp; KhoGheTheoSuat kg; KhoDonHang kd; KhoVe kv;
        bool napOk = khoiTaoDuLieuDatVeMau(dsSuat, kp, kg, kd, kv, loi);

        int tongViTri = 0, tongBanDuoc = 0, tongVip = 0;
        for (size_t i = 0; i < kp.danhSach.size(); ++i) {
            tongViTri += static_cast<int>(kp.danhSach[i].danhSachGhe.size());
            for (size_t j = 0; j < kp.danhSach[i].danhSachGhe.size(); ++j) {
                if (kp.danhSach[i].danhSachGhe[j].banDuoc) ++tongBanDuoc;
                if (kp.danhSach[i].danhSachGhe[j].loaiGhe == GHE_VIP) ++tongVip;
            }
        }

        int trongSC001 = 0, daBanSC001 = 0;
        demGheTrong(kg, kp, *sc001, trongSC001);
        demGheDaBan(kg, kp, *sc001, daBanSC001);

        bool dat = napOk && kp.danhSach.size() == 6 && tongViTri == 248 &&
            tongBanDuoc == 242 && tongVip == 50 &&
            kd.danhSach.size() == 8 && kv.danhSach.size() == 14 &&
            tinhTongDoanhThu(kd) == 1047250 &&
            trongSC001 == 13 && daBanSC001 == 4;

        inKetQuaCa("KT-01", dat,
            "6 phong (248 vi tri/242 ban duoc/50 VIP), 8 don, 14 ve, doanh thu 1.047.250d, SC001 13 trong/4 ban",
            soDat, tongCa);
    }

    // 2. R2-01 & 3. KT-03: Mua A3, A4 thanh cong roi thu mua lai A3
    {
        KhoPhongChieu kp; KhoGheTheoSuat kg; KhoDonHang kd; KhoVe kv;
        khoiTaoDuLieuDatVeMau(dsSuat, kp, kg, kd, kv, loi);

        int diemKH001 = 25;
        YeuCauDatVe yc;
        yc.maKhachHang = "KH001";
        yc.phanTramGiam = layMucGiamGiaStub(diemKH001);
        yc.suat = *sc001;
        yc.thoiDiemHienTai = mocGoc;
        yc.dsMaGhe = { "A3", "A4" };
        yc.thanhToanThanhCong = true;

        KetQuaDatVe kq = datMuaVe(yc, kp, kg, kd, kv);
        if (kq.thanhCong)
            diemKH001 += kq.tongDiemCong;

        bool datR201 = kq.thanhCong &&
            kq.donHang.maDon == "DH000009" &&
            kq.danhSachVe.size() == 2 &&
            kq.danhSachVe[0].maVe == "V000015" &&
            kq.danhSachVe[1].maVe == "V000016" &&
            kq.donHang.tongTien == 150000 &&
            kq.tongDiemCong == 14 &&
            diemKH001 == 39 &&
            kq.soGheTrongSau == 11 &&
            kq.soGheDaBanSau == 6 &&
            kd.danhSach.size() == 9 &&
            kv.danhSach.size() == 16 &&
            tinhTongDoanhThu(kd) == 1197250;

        inKetQuaCa("R2-01", datR201,
            "KH001 mua A3,A4 SC001 -> DH000009, V000015-V000016, 150.000d, +14 diem (KH001=39), 11 trong/6 ban",
            soDat, tongCa);

        YeuCauDatVe ycLap = yc;
        ycLap.dsMaGhe = { "A3" };
        KetQuaDatVe kqLap = datMuaVe(ycLap, kp, kg, kd, kv);
        int trongSau = 0, banSau = 0;
        demGheTrong(kg, kp, *sc001, trongSau);
        demGheDaBan(kg, kp, *sc001, banSau);

        bool datKT03 = !kqLap.thanhCong && kd.danhSach.size() == 9 &&
            kv.danhSach.size() == 16 && tinhTongDoanhThu(kd) == 1197250 &&
            trongSau == 11 && banSau == 6;

        inKetQuaCa("KT-03", datKT03,
            "Mua lai A3 bi tu choi, giu nguyen 9 don, 16 ve, 1.197.250d, 11 trong/6 ban",
            soDat, tongCa);
    }

    // 4. R2-02: Ghe da ban, trung trong don, khoa, ngoai so do, rong, chu thuong
    {
        KhoPhongChieu kp; KhoGheTheoSuat kg; KhoDonHang kd; KhoVe kv;
        khoiTaoDuLieuDatVeMau(dsSuat, kp, kg, kd, kv, loi);

        vector<vector<string>> caLoi = {
            { "A2", "A3" },
            { "A3", "A3" },
            { "A6" },
            { "A7" },
            {},
            { "a3" }
        };

        bool tatCaTuChoi = true;
        for (size_t i = 0; i < caLoi.size(); ++i) {
            YeuCauDatVe yc;
            yc.maKhachHang = "KH001";
            yc.phanTramGiam = 0;
            yc.suat = *sc001;
            yc.thoiDiemHienTai = mocGoc;
            yc.dsMaGhe = caLoi[i];
            yc.thanhToanThanhCong = true;

            if (datMuaVe(yc, kp, kg, kd, kv).thanhCong)
                tatCaTuChoi = false;
        }

        int trongSau = 0, banSau = 0;
        demGheTrong(kg, kp, *sc001, trongSau);
        demGheDaBan(kg, kp, *sc001, banSau);

        bool dat = tatCaTuChoi && kd.danhSach.size() == 8 && kv.danhSach.size() == 14 &&
            tinhTongDoanhThu(kd) == 1047250 && trongSau == 13 && banSau == 4;

        inKetQuaCa("R2-02", dat,
            "Tu choi A2/A3, A3/A3, A6, A7, rong, 'a3'; du lieu giu nguyen",
            soDat, tongCa);
    }

    // 5. R2-03: Thanh toan gia lap that bai
    {
        KhoPhongChieu kp; KhoGheTheoSuat kg; KhoDonHang kd; KhoVe kv;
        khoiTaoDuLieuDatVeMau(dsSuat, kp, kg, kd, kv, loi);

        YeuCauDatVe yc;
        yc.maKhachHang = "KH001";
        yc.phanTramGiam = 0;
        yc.suat = *sc001;
        yc.thoiDiemHienTai = mocGoc;
        yc.dsMaGhe = { "A3", "A4" };
        yc.thanhToanThanhCong = false;

        KetQuaDatVe kq = datMuaVe(yc, kp, kg, kd, kv);
        int trongSau = 0, banSau = 0;
        demGheTrong(kg, kp, *sc001, trongSau);
        demGheDaBan(kg, kp, *sc001, banSau);

        bool dat = !kq.thanhCong && kd.danhSach.size() == 8 && kv.danhSach.size() == 14 &&
            tinhTongDoanhThu(kd) == 1047250 && trongSau == 13 && banSau == 4;

        inKetQuaCa("R2-03", dat,
            "Thanh toan that bai khong tao don/ve, SC001 giu 13 trong/4 ban",
            soDat, tongCa);
    }

    // 6. KT-04: SILVER + VIP (90.250d, 9 diem) va khach 98 diem mua thuong (75.000d, +7 -> 105 SILVER)
    {
        KhoPhongChieu kp1; KhoGheTheoSuat kg1; KhoDonHang kd1; KhoVe kv1;
        khoiTaoDuLieuDatVeMau(dsSuat, kp1, kg1, kd1, kv1, loi);

        YeuCauDatVe ycVip;
        ycVip.maKhachHang = "KH002";
        ycVip.phanTramGiam = layMucGiamGiaStub(119); // SILVER: 5%
        ycVip.suat = *sc001;
        ycVip.thoiDiemHienTai = mocGoc;
        ycVip.dsMaGhe = { "C1" }; // R02 hang C la VIP (+20.000)
        ycVip.thanhToanThanhCong = true;
        KetQuaDatVe kqVip = datMuaVe(ycVip, kp1, kg1, kd1, kv1);

        KhoPhongChieu kp2; KhoGheTheoSuat kg2; KhoDonHang kd2; KhoVe kv2;
        khoiTaoDuLieuDatVeMau(dsSuat, kp2, kg2, kd2, kv2, loi);

        int diem98 = 98;
        YeuCauDatVe yc98;
        yc98.maKhachHang = "KH006";
        yc98.phanTramGiam = layMucGiamGiaStub(diem98); // STANDARD: 0%
        yc98.suat = *sc001;
        yc98.thoiDiemHienTai = mocGoc;
        yc98.dsMaGhe = { "A3" };
        yc98.thanhToanThanhCong = true;
        KetQuaDatVe kq98 = datMuaVe(yc98, kp2, kg2, kd2, kv2);
        if (kq98.thanhCong)
            diem98 += kq98.tongDiemCong;

        bool dat = kqVip.thanhCong && kqVip.donHang.tongTien == 90250 && kqVip.tongDiemCong == 9 &&
            kq98.thanhCong && kq98.donHang.tongTien == 75000 && kq98.tongDiemCong == 7 &&
            diem98 == 105 && layMucGiamGiaStub(diem98) == 5;

        inKetQuaCa("KT-04", dat,
            "SILVER+VIP=90.250d (+9); 98 diem mua thuong=75.000d (+7 -> 105, lan sau giam 5%)",
            soDat, tongCa);
    }

    // 7. RB-03 / MC1-RB04 / KT-02: Chua dang nhap, moc 18:00 bang gio chieu, dong ban, chua cong bo, da huy
    {
        KhoPhongChieu kp; KhoGheTheoSuat kg; KhoDonHang kd; KhoVe kv;
        khoiTaoDuLieuDatVeMau(dsSuat, kp, kg, kd, kv, loi);

        YeuCauDatVe yc;
        yc.maKhachHang = "";
        yc.suat = *sc001;
        yc.thoiDiemHienTai = mocGoc;
        yc.dsMaGhe = { "A3" };
        yc.thanhToanThanhCong = true;
        bool okChuaDN = !datMuaVe(yc, kp, kg, kd, kv).thanhCong;

        yc.maKhachHang = "KH001";
        yc.thoiDiemHienTai = { "2026-12-05", "18:00" };
        bool okDungGio = !datMuaVe(yc, kp, kg, kd, kv).thanhCong;

        yc.thoiDiemHienTai = mocGoc;
        SuatChieu scDong = *sc001; scDong.trangThai = DONG_BAN;
        yc.suat = scDong;
        bool okDong = !datMuaVe(yc, kp, kg, kd, kv).thanhCong;

        SuatChieu scChuaCB = *sc001; scChuaCB.daCongBo = false;
        yc.suat = scChuaCB;
        bool okChuaCB = !datMuaVe(yc, kp, kg, kd, kv).thanhCong;

        SuatChieu scHuy = *sc001; scHuy.trangThai = DA_HUY;
        yc.suat = scHuy;
        bool okHuy = !datMuaVe(yc, kp, kg, kd, kv).thanhCong;

        inKetQuaCa("RB-03/KT-02", okChuaDN && okDungGio && okDong && okChuaCB && okHuy,
            "Chan mua khi chua dang nhap, dung gio 18:00, dong ban, chua cong bo, da huy",
            soDat, tongCa);
    }

    // 8. KT-06: Kiem tra ngay/gio/ma ghe sai dinh dang
    {
        int h = -1, c = -1;
        bool dat = !kiemTraNgayHopLe("2026-02-31") &&
            !kiemTraNgayHopLe("2026-02-29") &&
            kiemTraNgayHopLe("2024-02-29") &&
            !kiemTraGioHopLe("25:00") &&
            !kiemTraGioHopLe("18:60") &&
            kiemTraGioHopLe("00:00") &&
            !phanTichMaGhe("A01", 3, 6, h, c) &&
            !phanTichMaGhe("", 3, 6, h, c);

        inKetQuaCa("KT-06", dat,
            "Bat loi 31/02/2026, 29/02/2026, 25:00, 18:60, A01, rong; nhan nam nhuan 2024-02-29",
            soDat, tongCa);
    }

    // 9. Doc lap ghe giua hai suat cung phong R02 (SC001 da ban A2, SC003 chua ban A2)
    {
        KhoPhongChieu kp; KhoGheTheoSuat kg; KhoDonHang kd; KhoVe kv;
        khoiTaoDuLieuDatVeMau(dsSuat, kp, kg, kd, kv, loi);

        YeuCauDatVe yc;
        yc.maKhachHang = "KH001";
        yc.phanTramGiam = 0;
        yc.suat = *sc003;
        yc.thoiDiemHienTai = mocGoc;
        yc.dsMaGhe = { "A2" };
        yc.thanhToanThanhCong = true;

        KetQuaDatVe kq = datMuaVe(yc, kp, kg, kd, kv);
        int trong1 = 0, ban1 = 0, trong3 = 0, ban3 = 0;
        demGheTrong(kg, kp, *sc001, trong1);
        demGheDaBan(kg, kp, *sc001, ban1);
        demGheTrong(kg, kp, *sc003, trong3);
        demGheDaBan(kg, kp, *sc003, ban3);

        bool dat = kq.thanhCong && trong3 == 16 && ban3 == 1 && trong1 == 13 && ban1 == 4;
        inKetQuaCa("DL-GHE", dat,
            "Mua A2 tren SC003 (R02) thanh cong (16 trong/1 ban), khong anh huong SC001 (13 trong/4 ban)",
            soDat, tongCa);
    }

    // 10. Sinh ma don tu max + 1 (khong dung size() + 1)
    {
        KhoPhongChieu kp; KhoGheTheoSuat kg; KhoDonHang kd; KhoVe kv;
        khoiTaoDuLieuDatVeMau(dsSuat, kp, kg, kd, kv, loi);

        Ve vNhay;
        vNhay.maVe = "V000050"; vNhay.maDon = "DH000050"; vNhay.maSuat = "SC003"; vNhay.maGhe = "A1";
        vNhay.giaCoBan = 90000; vNhay.phuThu = 0; vNhay.giaThucTra = 90000; vNhay.diemCong = 9;
        themVe(kv, vNhay, loi);

        DonHang dNhay;
        dNhay.maDon = "DH000050"; dNhay.maKhachHang = "KH001"; dNhay.maSuat = "SC003";
        dNhay.ngayMua = "2026-12-05"; dNhay.gioMua = "07:50"; dNhay.phanTramGiam = 0;
        dNhay.tongTien = 90000; dNhay.tongDiemCong = 9; dNhay.danhSachMaVe = { "V000050" };
        themDonHang(kd, dNhay, loi);

        bool dat = (sinhMaDonTiepTheo(kd) == "DH000051") &&
            (taoMaVeTuSoThuTu(kv.soThuTuLonNhat + 1) == "V000051");

        inKetQuaCa("MA-MAX", dat,
            "Co DH000050/V000050 -> ma tiep theo sinh la DH000051/V000051 (khong trung)",
            soDat, tongCa);
    }

    cout << "\n>>> TONG KET KIEM THU TU DONG: " << soDat << "/" << tongCa << " ca DAT <<<\n";

    // Phan tuong tac de demo so do ghe va chup anh bao cao
    cout << "\nBan co muon mo Menu Dat Ve tuong tac cho SC001 (KH001 - 25 diem)? (1: Co, 0: Khong): ";
    string chon;
    if (getline(cin, chon) && boKhoangTrangGhe(chon) == "1") {
        KhoPhongChieu kp; KhoGheTheoSuat kg; KhoDonHang kd; KhoVe kv;
        if (!khoiTaoDuLieuDatVeMau(dsSuat, kp, kg, kd, kv, loi)) {
            cout << "[Loi] " << loi << "\n";
            return 1;
        }

        int diemKH001 = 25;
        chayMenuDatVe(*sc001, "Doraemon", "KH001", layMucGiamGiaStub(diemKH001),
            mocGoc, kp, kg, kd, kv);
    }

    return (soDat == tongCa) ? 0 : 1;
}