#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

#include "../../data_core/models/KieuDuLieu.h"
#include "../../data_core/models/SuatChieu.h"
#include "../../data_core/persistence/DuLieuDatVe.h"
#include "../../data_core/persistence/LuuTru.h"
#include "../../data_core/repositories/KhoDonHang.h"
#include "../../data_core/repositories/KhoGheTheoSuat.h"
#include "../../data_core/repositories/KhoPhongChieu.h"
#include "../../data_core/repositories/KhoVe.h"
#include "../../data_core/services/QuanLyDatVe.h"
#include "../../data_core/structures/MaTranGhe.h"

using namespace std;

static long long tinhTongDoanhThu(const KhoDonHang& khoDon) {
    long long tong = 0;
    for (size_t i = 0; i < khoDon.danhSach.size(); ++i)
        tong += khoDon.danhSach[i].tongTien;
    return tong;
}

static const SuatChieu* timSuat(const vector<SuatChieu>& ds, const string& maSuat) {
    for (size_t i = 0; i < ds.size(); ++i) {
        if (ds[i].maSuat == maSuat)
            return &ds[i];
    }
    return nullptr;
}

static void inCa(const string& maCa, bool dat, const string& moTa, int& soDat, int& tongCa) {
    ++tongCa;
    if (dat)
        ++soDat;
    cout << (dat ? "[DAT]       " : "[KHONG DAT] ") << maCa << " - " << moTa << "\n";
}

static bool thayChuoiTrongFile(const string& duongDan, const string& cu, const string& moi) {
    ifstream in(duongDan, ios::binary);
    if (!in.is_open())
        return false;
    string noiDung((istreambuf_iterator<char>(in)), istreambuf_iterator<char>());
    in.close();

    size_t viTri = noiDung.find(cu);
    if (viTri == string::npos)
        return false;
    noiDung.replace(viTri, cu.size(), moi);

    ofstream out(duongDan, ios::binary | ios::trunc);
    if (!out.is_open())
        return false;
    out << noiDung;
    return !out.fail();
}

static bool themDongCuoiFile(const string& duongDan, const string& dongMoi) {
    ofstream out(duongDan, ios::binary | ios::app);
    if (!out.is_open())
        return false;
    out << dongMoi << '\n';
    return !out.fail();
}

static void xoaThuMucTam(const string& thuMuc) {
    error_code ec;
    filesystem::remove_all(filesystem::path(thuMuc), ec);
}

static void themBomVaCrlf(const string& duongDan) {
    ifstream in(duongDan, ios::binary);
    string noiDung((istreambuf_iterator<char>(in)), istreambuf_iterator<char>());
    in.close();

    string moi = "\xEF\xBB\xBF";
    for (size_t i = 0; i < noiDung.size(); ++i) {
        if (noiDung[i] == '\n')
            moi += "\r\n";
        else
            moi.push_back(noiDung[i]);
    }
    moi += "\r\n   \r\n";

    ofstream out(duongDan, ios::binary | ios::trunc);
    out << moi;
}

int main() {
    cout << "=================================================================\n";
    cout << "  KIEM THU LUU TRU CSV (LuuTru.*) - MODULE R2/M07 - NHOM 08\n";
    cout << "=================================================================\n\n";

    const vector<SuatChieu> dsSuat = laySuatChieuMauDatVe();
    const SuatChieu* sc001 = timSuat(dsSuat, "SC001");
    ThoiDiem mocGoc;
    const string thuMucTam = "test_csv_tmp";
    int soDat = 0;
    int tongCa = 0;
    string loi;

    // 1. LT-01: Helper CSV dung chung (dau phay, ngoac kep, thoat chuoi, BOM, loi)
    {
        vector<string> cot;
        bool ok1 = tachDongCsv("\"Phim: Phan 1, 2\",\"Ban \"\"dac biet\"\"\",90000,", cot, loi) &&
            cot.size() == 4 &&
            cot[0] == "Phim: Phan 1, 2" &&
            cot[1] == "Ban \"dac biet\"" &&
            cot[2] == "90000" &&
            cot[3] == "";

        string dongGhep = ghepDongCsv(cot);
        vector<string> cotSau;
        bool ok2 = tachDongCsv(dongGhep, cotSau, loi) && cotSau == cot;

        vector<string> cotLoi;
        bool ok3 = !tachDongCsv("\"thieu ngoac,123", cotLoi, loi) &&
            !tachDongCsv("\"abc\"x,123", cotLoi, loi) &&
            !tachDongCsv("a\"b,123", cotLoi, loi);

        bool ok4 = (xoaBomUtf8("\xEF\xBB\xBFmaPhong") == "maPhong") &&
            dongChiCoKhoangTrang("  \t\r\n");

        inCa("LT-01", ok1 && ok2 && ok3 && ok4,
            "Helper CSV tach/ghep dung dau phay, \"\", cot rong cuoi, BOM; bat loi ngoac kep sai",
            soDat, tongCa);
    }

    // 2. LT-02: Ghi va doc lai bo du lieu mau goc (6 phong, 8 don, 14 ve, 1.047.250d)
    {
        xoaThuMucTam(thuMucTam);
        KhoPhongChieu kpGoc; KhoGheTheoSuat kgGoc; KhoDonHang kdGoc; KhoVe kvGoc;
        bool napMau = khoiTaoDuLieuDatVeMau(dsSuat, kpGoc, kgGoc, kdGoc, kvGoc, loi);
        bool ghiOk = napMau && ghiDuLieuDatVeCsv(thuMucTam, kpGoc, kdGoc, kvGoc, loi);

        KhoPhongChieu kpDoc; KhoGheTheoSuat kgDoc; KhoDonHang kdDoc; KhoVe kvDoc;
        bool docOk = ghiOk && docDuLieuDatVeCsv(thuMucTam, dsSuat, kpDoc, kgDoc, kdDoc, kvDoc, loi);

        int trongSC001 = 0, banSC001 = 0;
        demGheTrong(kgDoc, kpDoc, *sc001, trongSC001);
        demGheDaBan(kgDoc, kpDoc, *sc001, banSC001);

        bool dat = docOk &&
            kpDoc.danhSach.size() == 6 &&
            kdDoc.danhSach.size() == 8 &&
            kvDoc.danhSach.size() == 14 &&
            tinhTongDoanhThu(kdDoc) == 1047250 &&
            trongSC001 == 13 && banSC001 == 4;

        inCa("LT-02", dat,
            "Ghi 4 CSV va doc lai khop 6 phong, 8 don, 14 ve, 1.047.250d, SC001 13 trong/4 ban",
            soDat, tongCa);
    }

    // 3. LT-03: Giao dich dat ve -> ghi CSV -> nap lai kho moi -> khong cho mua lai A3/A4
    {
        KhoPhongChieu kp; KhoGheTheoSuat kg; KhoDonHang kd; KhoVe kv;
        docDuLieuDatVeCsv(thuMucTam, dsSuat, kp, kg, kd, kv, loi);

        YeuCauDatVe yc;
        yc.maKhachHang = "KH001";
        yc.phanTramGiam = 0;
        yc.suat = *sc001;
        yc.thoiDiemHienTai = mocGoc;
        yc.dsMaGhe = { "A3", "A4" };
        yc.thanhToanThanhCong = true;

        KetQuaDatVe kq = datMuaVe(yc, kp, kg, kd, kv);
        bool ghiOk = kq.thanhCong && ghiDuLieuDatVeCsv(thuMucTam, kp, kd, kv, loi);

        KhoPhongChieu kpMoi; KhoGheTheoSuat kgMoi; KhoDonHang kdMoi; KhoVe kvMoi;
        bool docOk = ghiOk && docDuLieuDatVeCsv(thuMucTam, dsSuat, kpMoi, kgMoi, kdMoi, kvMoi, loi);

        int trongSau = 0, banSau = 0;
        demGheTrong(kgMoi, kpMoi, *sc001, trongSau);
        demGheDaBan(kgMoi, kpMoi, *sc001, banSau);

        YeuCauDatVe ycLap = yc;
        ycLap.dsMaGhe = { "A3" };
        bool chanMuaLai = !datMuaVe(ycLap, kpMoi, kgMoi, kdMoi, kvMoi).thanhCong;

        bool dat = docOk && chanMuaLai &&
            kdMoi.danhSach.size() == 9 &&
            kvMoi.danhSach.size() == 16 &&
            tinhTongDoanhThu(kdMoi) == 1197250 &&
            trongSau == 11 && banSau == 6 &&
            sinhMaDonTiepTheo(kdMoi) == "DH000010" &&
            kvMoi.soThuTuLonNhat == 16;

        inCa("LT-03", dat,
            "Luu sau khi mua A3,A4 -> nap lai du 9 don, 16 ve, 1.197.250d, chan mua lai A3, ma ke DH000010",
            soDat, tongCa);
    }

    // 4. LT-04: CSV co UTF-8 BOM, CRLF va dong trong van doc dung
    {
        themBomVaCrlf(thuMucTam + "/" + TEN_FILE_PHONG_CHIEU);
        themBomVaCrlf(thuMucTam + "/" + TEN_FILE_DON_HANG);
        KhoPhongChieu kp; KhoGheTheoSuat kg; KhoDonHang kd; KhoVe kv;
        bool docOk = docDuLieuDatVeCsv(thuMucTam, dsSuat, kp, kg, kd, kv, loi);

        inCa("LT-04", docOk && kd.danhSach.size() == 9 && kv.danhSach.size() == 16,
            "Doc thanh cong CSV co BOM UTF-8, xuong dong CRLF va dong trong cuoi file",
            soDat, tongCa);
    }

    // 5. LT-05: Tieu de sai -> tu choi va giu nguyen kho hien tai (DL-07)
    {
        KhoPhongChieu kp; KhoGheTheoSuat kg; KhoDonHang kd; KhoVe kv;
        khoiTaoDuLieuDatVeMau(dsSuat, kp, kg, kd, kv, loi);

        string thuMucLoi = thuMucTam + "_header";
        xoaThuMucTam(thuMucLoi);
        ghiDuLieuDatVeCsv(thuMucLoi, kp, kd, kv, loi);
        thayChuoiTrongFile(thuMucLoi + "/" + TEN_FILE_DON_HANG, "tongTien", "soTien");

        bool biChan = !docDuLieuDatVeCsv(thuMucLoi, dsSuat, kp, kg, kd, kv, loi);
        bool giuNguyen = kd.danhSach.size() == 8 && kv.danhSach.size() == 14 &&
            tinhTongDoanhThu(kd) == 1047250;
        xoaThuMucTam(thuMucLoi);

        inCa("LT-05", biChan && giuNguyen,
            "Sai ten cot tieu de -> tu choi nap, kho cu giu nguyen 8 don/14 ve/1.047.250d",
            soDat, tongCa);
    }

    // 6. LT-06: Sua sai tongTien don hang -> phat hien lech doi soat, giu nguyen kho cu
    {
        KhoPhongChieu kp; KhoGheTheoSuat kg; KhoDonHang kd; KhoVe kv;
        khoiTaoDuLieuDatVeMau(dsSuat, kp, kg, kd, kv, loi);

        string thuMucLoi = thuMucTam + "_tong";
        xoaThuMucTam(thuMucLoi);
        ghiDuLieuDatVeCsv(thuMucLoi, kp, kd, kv, loi);
        thayChuoiTrongFile(thuMucLoi + "/" + TEN_FILE_DON_HANG, "142500", "140000");

        bool biChan = !docDuLieuDatVeCsv(thuMucLoi, dsSuat, kp, kg, kd, kv, loi);
        bool giuNguyen = kd.danhSach.size() == 8 && tinhTongDoanhThu(kd) == 1047250;
        xoaThuMucTam(thuMucLoi);

        inCa("LT-06", biChan && giuNguyen,
            "Sua lech tongTien DH000003 -> bi chan doi soat, khong ghi de kho dang dung",
            soDat, tongCa);
    }

    // 7. LT-07: Ve nam tren ghe khoa A6 (R02) -> tu choi khi dung lai so do ghe (DL-05)
    {
        KhoPhongChieu kp; KhoGheTheoSuat kg; KhoDonHang kd; KhoVe kv;
        khoiTaoDuLieuDatVeMau(dsSuat, kp, kg, kd, kv, loi);

        string thuMucLoi = thuMucTam + "_ghekhoa";
        xoaThuMucTam(thuMucLoi);
        ghiDuLieuDatVeCsv(thuMucLoi, kp, kd, kv, loi);
        thayChuoiTrongFile(thuMucLoi + "/" + TEN_FILE_VE,
            "V000002,DH000002,SC001,A2,",
            "V000002,DH000002,SC001,A6,");

        bool biChan = !docDuLieuDatVeCsv(thuMucLoi, dsSuat, kp, kg, kd, kv, loi);
        bool giuNguyen = kv.danhSach.size() == 14;
        xoaThuMucTam(thuMucLoi);

        inCa("LT-07", biChan && giuNguyen,
            "Ve tro vao ghe khoa A6 (R02) -> bi chan khi dung lai trang thai ghe tu ve",
            soDat, tongCa);
    }

    // 8. LT-08: Ve mo coi va thu muc khong ton tai -> bao loi an toan
    {
        KhoPhongChieu kp; KhoGheTheoSuat kg; KhoDonHang kd; KhoVe kv;
        khoiTaoDuLieuDatVeMau(dsSuat, kp, kg, kd, kv, loi);

        string thuMucLoi = thuMucTam + "_mocoi";
        xoaThuMucTam(thuMucLoi);
        ghiDuLieuDatVeCsv(thuMucLoi, kp, kd, kv, loi);
        themDongCuoiFile(thuMucLoi + "/" + TEN_FILE_VE,
            "V000099,DH000001,SC003,A1,90000,0,90000,9,DA_PHAT_HANH");

        bool chanMoCoi = !docDuLieuDatVeCsv(thuMucLoi, dsSuat, kp, kg, kd, kv, loi);
        bool chanThieuDir = !docDuLieuDatVeCsv(thuMucTam + "_khong_ton_tai",
            dsSuat, kp, kg, kd, kv, loi);
        bool giuNguyen = kd.danhSach.size() == 8 && kv.danhSach.size() == 14;
        xoaThuMucTam(thuMucLoi);

        inCa("LT-08", chanMoCoi && chanThieuDir && giuNguyen,
            "Bat loi ve mo coi V000099 va thu muc khong ton tai; kho cu giu nguyen",
            soDat, tongCa);
    }

    xoaThuMucTam(thuMucTam);

    cout << "\n>>> TONG KET KIEM THU LUU TRU CSV: " << soDat << "/" << tongCa << " ca DAT <<<\n";

    // Xuat bo 4 CSV mau vao data_core/data/ de commit cung phim.csv & suat_chieu.csv
    cout << "\nBan co muon xuat 4 file CSV mau vao ../data_core/data/ khong? (1: Co, 0: Khong): ";
    string chon;
    if (getline(cin, chon) && boKhoangTrangGhe(chon) == "1") {
        KhoPhongChieu kp; KhoGheTheoSuat kg; KhoDonHang kd; KhoVe kv;
        if (!khoiTaoDuLieuDatVeMau(dsSuat, kp, kg, kd, kv, loi)) {
            cout << "[Loi] " << loi << "\n";
            return 1;
        }
        if (!ghiDuLieuDatVeCsv("../data_core/data", kp, kd, kv, loi)) {
            cout << "[Loi] " << loi << "\n";
            return 1;
        }
        cout << "[OK] Da xuat phong_chieu.csv, ghe.csv, don_hang.csv, ve.csv vao data_core/data/.\n";
    }

    return (soDat == tongCa) ? 0 : 1;
}