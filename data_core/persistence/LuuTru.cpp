#include "LuuTru.h"

#include <filesystem>
#include <fstream>
#include <limits>
#include <unordered_map>
#include <utility>
#include "../models/Ghe.h"
#include "../models/KieuDuLieu.h"
#include "../services/QuanLyDatVe.h"
#include "../structures/MaTranGhe.h"

string xoaBomUtf8(const string& dong) {
    if (dong.size() >= 3 &&
        static_cast<unsigned char>(dong[0]) == 0xEF &&
        static_cast<unsigned char>(dong[1]) == 0xBB &&
        static_cast<unsigned char>(dong[2]) == 0xBF) {
        return dong.substr(3);
    }
    return dong;
}

string boCrCuoiDong(const string& dong) {
    if (!dong.empty() && dong.back() == '\r')
        return dong.substr(0, dong.size() - 1);
    return dong;
}

bool dongChiCoKhoangTrang(const string& dong) {
    for (size_t i = 0; i < dong.size(); ++i) {
        if (dong[i] != ' ' && dong[i] != '\t' && dong[i] != '\r' && dong[i] != '\n')
            return false;
    }
    return true;
}

bool tachDongCsv(const string& dong, vector<string>& cacCot, string& lyDoLoi) {
    cacCot.clear();
    lyDoLoi.clear();

    if (dong.empty())
        return true;

    size_t i = 0;
    while (true) {
        string truong;
        if (i < dong.size() && dong[i] == '"') {
            ++i;
            bool daDong = false;
            while (i < dong.size()) {
                if (dong[i] == '"') {
                    if (i + 1 < dong.size() && dong[i + 1] == '"') {
                        truong.push_back('"');
                        i += 2;
                    }
                    else {
                        daDong = true;
                        ++i;
                        break;
                    }
                }
                else {
                    truong.push_back(dong[i]);
                    ++i;
                }
            }

            if (!daDong) {
                lyDoLoi = "Thieu dau ngoac kep dong trong dong CSV.";
                cacCot.clear();
                return false;
            }
            if (i < dong.size() && dong[i] != ',') {
                lyDoLoi = "Ky tu khong hop le sau dau ngoac kep dong trong dong CSV.";
                cacCot.clear();
                return false;
            }
        }
        else {
            while (i < dong.size() && dong[i] != ',') {
                if (dong[i] == '"') {
                    lyDoLoi = "Dau ngoac kep nam trong truong CSV khong duoc bao ngoac kep.";
                    cacCot.clear();
                    return false;
                }
                truong.push_back(dong[i]);
                ++i;
            }
        }

        cacCot.push_back(truong);
        if (i < dong.size() && dong[i] == ',') {
            ++i;
            continue;
        }
        break;
    }

    return true;
}

string thoatTruongCsv(const string& giaTri) {
    bool canBaoNgoac = false;
    for (size_t i = 0; i < giaTri.size(); ++i) {
        char c = giaTri[i];
        if (c == ',' || c == '"' || c == '\n' || c == '\r') {
            canBaoNgoac = true;
            break;
        }
    }

    if (!canBaoNgoac)
        return giaTri;

    string kq = "\"";
    for (size_t i = 0; i < giaTri.size(); ++i) {
        if (giaTri[i] == '"')
            kq += "\"\"";
        else
            kq.push_back(giaTri[i]);
    }
    kq.push_back('"');
    return kq;
}

string ghepDongCsv(const vector<string>& cacCot) {
    string dong;
    for (size_t i = 0; i < cacCot.size(); ++i) {
        if (i > 0)
            dong.push_back(',');
        dong += thoatTruongCsv(cacCot[i]);
    }
    return dong;
}

static bool docSoLongLong(const string& goc, long long& ketQua) {
    string s = boKhoangTrangGhe(goc);
    if (s.empty())
        return false;

    size_t i = 0;
    bool am = false;
    if (s[0] == '-' || s[0] == '+') {
        am = (s[0] == '-');
        i = 1;
        if (i >= s.size())
            return false;
    }

    unsigned long long gioiHan = am
        ? static_cast<unsigned long long>(numeric_limits<long long>::max()) + 1ULL
        : static_cast<unsigned long long>(numeric_limits<long long>::max());

    unsigned long long giaTri = 0;
    for (; i < s.size(); ++i) {
        if (s[i] < '0' || s[i] > '9')
            return false;
        unsigned long long chuSo = static_cast<unsigned long long>(s[i] - '0');
        if (giaTri > (gioiHan - chuSo) / 10ULL)
            return false;
        giaTri = giaTri * 10ULL + chuSo;
    }

    if (am) {
        if (giaTri == static_cast<unsigned long long>(numeric_limits<long long>::max()) + 1ULL)
            ketQua = numeric_limits<long long>::min();
        else
            ketQua = -static_cast<long long>(giaTri);
    }
    else {
        ketQua = static_cast<long long>(giaTri);
    }

    return true;
}

static bool docSoInt(const string& goc, int& ketQua) {
    long long tam = 0;
    if (!docSoLongLong(goc, tam))
        return false;
    if (tam < numeric_limits<int>::min() || tam > numeric_limits<int>::max())
        return false;
    ketQua = static_cast<int>(tam);
    return true;
}

static bool docBool01(const string& goc, bool& ketQua) {
    string s = boKhoangTrangGhe(goc);
    if (s == "1") {
        ketQua = true;
        return true;
    }
    if (s == "0") {
        ketQua = false;
        return true;
    }
    return false;
}

static bool tachDanhSachMaVe(const string& chuoi, vector<string>& dsMaVe, string& lyDoLoi) {
    dsMaVe.clear();
    if (chuoi.empty()) {
        lyDoLoi = "Danh sach ma ve trong don bi rong.";
        return false;
    }

    size_t batDau = 0;
    while (true) {
        size_t viTri = chuoi.find(';', batDau);
        string token = (viTri == string::npos)
            ? chuoi.substr(batDau)
            : chuoi.substr(batDau, viTri - batDau);
        token = boKhoangTrangGhe(token);
        if (token.empty()) {
            lyDoLoi = "Danh sach ma ve chua phan tu rong: " + chuoi;
            dsMaVe.clear();
            return false;
        }
        dsMaVe.push_back(token);
        if (viTri == string::npos)
            break;
        batDau = viTri + 1;
    }

    return true;
}

static string noiDanhSachMaVe(const vector<string>& dsMaVe) {
    string kq;
    for (size_t i = 0; i < dsMaVe.size(); ++i) {
        if (i > 0)
            kq.push_back(';');
        kq += dsMaVe[i];
    }
    return kq;
}

struct DongCsvCoSo {
    size_t soDong = 0;
    vector<string> cot;
};

static bool docBangCsvCoKiemHeader(
    const string& duongDan,
    const string& tenHienThi,
    const vector<string>& headerChuan,
    vector<DongCsvCoSo>& cacDongDuLieu,
    string& lyDoLoi
) {
    cacDongDuLieu.clear();

    ifstream in(duongDan, ios::binary);
    if (!in.is_open()) {
        lyDoLoi = "Khong mo duoc tap tin CSV: " + tenHienThi;
        return false;
    }

    string dongTho;
    size_t soDong = 0;
    bool daDocHeader = false;

    while (getline(in, dongTho)) {
        ++soDong;
        string dong = boCrCuoiDong(dongTho);
        if (soDong == 1)
            dong = xoaBomUtf8(dong);

        if (dongChiCoKhoangTrang(dong))
            continue;

        vector<string> cot;
        string loiTach;
        if (!tachDongCsv(dong, cot, loiTach)) {
            lyDoLoi = tenHienThi + " (dong " + to_string(soDong) + "): " + loiTach;
            cacDongDuLieu.clear();
            return false;
        }

        if (!daDocHeader) {
            if (cot.size() != headerChuan.size()) {
                lyDoLoi = tenHienThi + ": sai so cot tieu de.";
                return false;
            }
            for (size_t i = 0; i < headerChuan.size(); ++i) {
                if (boKhoangTrangGhe(cot[i]) != headerChuan[i]) {
                    lyDoLoi = tenHienThi + ": cot tieu de thu " + to_string(i + 1) +
                        " phai la '" + headerChuan[i] + "'.";
                    return false;
                }
            }
            daDocHeader = true;
            continue;
        }

        if (cot.size() != headerChuan.size()) {
            lyDoLoi = tenHienThi + " (dong " + to_string(soDong) + "): so cot khong khop tieu de (" +
                to_string(cot.size()) + " != " + to_string(headerChuan.size()) + ").";
            cacDongDuLieu.clear();
            return false;
        }

        DongCsvCoSo banGhi;
        banGhi.soDong = soDong;
        banGhi.cot = move(cot);
        cacDongDuLieu.push_back(move(banGhi));
    }

    if (in.bad()) {
        lyDoLoi = "Loi doc tap tin CSV: " + tenHienThi;
        cacDongDuLieu.clear();
        return false;
    }

    if (!daDocHeader) {
        lyDoLoi = tenHienThi + ": tap tin rong hoac thieu dong tieu de.";
        return false;
    }

    return true;
}

static bool ghiMotFileTam(const string& duongDanTam, const vector<string>& cacDong, string& lyDoLoi) {
    ofstream out(duongDanTam, ios::binary | ios::trunc);
    if (!out.is_open()) {
        lyDoLoi = "Khong tao duoc tap tin tam: " + duongDanTam;
        return false;
    }

    for (size_t i = 0; i < cacDong.size(); ++i) {
        out << cacDong[i] << '\n';
        if (out.fail()) {
            lyDoLoi = "Loi ghi du lieu vao tap tin tam: " + duongDanTam;
            return false;
        }
    }

    out.flush();
    out.close();
    if (out.fail()) {
        lyDoLoi = "Loi dong tap tin tam: " + duongDanTam;
        return false;
    }

    return true;
}

static bool thayTheBoFileAnToan(
    const vector<pair<string, string>>& capTamDich,
    string& lyDoLoi
) {
    vector<pair<string, string>> dsSaoLuu;  // (dich, bak)
    vector<string> dsDaThay;                // dich
    error_code ec;

    auto donDepTam = [&]() {
        for (size_t i = 0; i < capTamDich.size(); ++i) {
            error_code ecTam;
            filesystem::remove(filesystem::path(capTamDich[i].first), ecTam);
        }
        };

    auto khoiPhuc = [&]() {
        for (size_t i = 0; i < dsDaThay.size(); ++i) {
            error_code ecTam;
            filesystem::remove(filesystem::path(dsDaThay[i]), ecTam);
        }
        for (size_t i = 0; i < dsSaoLuu.size(); ++i) {
            error_code ecTam;
            filesystem::rename(filesystem::path(dsSaoLuu[i].second),
                filesystem::path(dsSaoLuu[i].first), ecTam);
        }
        donDepTam();
        };

    for (size_t i = 0; i < capTamDich.size(); ++i) {
        filesystem::path tam(capTamDich[i].first);
        filesystem::path dich(capTamDich[i].second);
        filesystem::path bak(capTamDich[i].second + ".bak");

        ec.clear();
        bool tonTai = filesystem::exists(dich, ec);
        if (ec) {
            lyDoLoi = "Khong kiem tra duoc tap tin dich: " + capTamDich[i].second;
            khoiPhuc();
            return false;
        }

        if (tonTai) {
            error_code ecXoaBak;
            filesystem::remove(bak, ecXoaBak);
            ec.clear();
            filesystem::rename(dich, bak, ec);
            if (ec) {
                lyDoLoi = "Khong tao duoc ban sao luu cho: " + capTamDich[i].second;
                khoiPhuc();
                return false;
            }
            dsSaoLuu.push_back(make_pair(capTamDich[i].second, bak.string()));
        }

        ec.clear();
        filesystem::rename(tam, dich, ec);
        if (ec) {
            lyDoLoi = "Khong thay the duoc tap tin dich: " + capTamDich[i].second;
            khoiPhuc();
            return false;
        }
        dsDaThay.push_back(capTamDich[i].second);
    }

    for (size_t i = 0; i < dsSaoLuu.size(); ++i) {
        error_code ecTam;
        filesystem::remove(filesystem::path(dsSaoLuu[i].second), ecTam);
    }

    return true;
}

bool ghiDuLieuDatVeCsv(
    const string& thuMuc,
    const KhoPhongChieu& khoPhong,
    const KhoDonHang& khoDon,
    const KhoVe& khoVe,
    string& lyDoLoi
) {
    lyDoLoi.clear();

    string thuMucChuan = boKhoangTrangGhe(thuMuc);
    if (thuMucChuan.empty()) {
        lyDoLoi = "Duong dan thu muc luu tru khong duoc de trong.";
        return false;
    }

    filesystem::path dir(thuMucChuan);
    error_code ec;
    filesystem::create_directories(dir, ec);
    if (ec) {
        lyDoLoi = "Khong tao hoac truy cap duoc thu muc luu tru: " + thuMucChuan;
        return false;
    }

    // 1. Chuan bi noi dung 4 bang CSV
    vector<string> dongPhong;
    dongPhong.push_back("maPhong,soHang,soCot");
    vector<string> dongGhe;
    dongGhe.push_back("maPhong,maGhe,hang,cot,loaiGhe,phuThu,banDuoc");

    for (size_t i = 0; i < khoPhong.danhSach.size(); ++i) {
        const PhongChieu& p = khoPhong.danhSach[i];
        dongPhong.push_back(ghepDongCsv({
            p.maPhong,
            to_string(p.soHang),
            to_string(p.soCot)
            }));

        for (size_t j = 0; j < p.danhSachGhe.size(); ++j) {
            const Ghe& g = p.danhSachGhe[j];
            dongGhe.push_back(ghepDongCsv({
                p.maPhong,
                g.maGhe,
                to_string(g.hang),
                to_string(g.cot),
                (g.loaiGhe == GHE_VIP) ? "VIP" : "THUONG",
                to_string(g.phuThu),
                g.banDuoc ? "1" : "0"
                }));
        }
    }

    vector<string> dongDon;
    dongDon.push_back("maDon,maKhachHang,maSuat,ngayMua,gioMua,phanTramGiam,tongTien,tongDiemCong,danhSachMaVe");
    for (size_t i = 0; i < khoDon.danhSach.size(); ++i) {
        const DonHang& d = khoDon.danhSach[i];
        dongDon.push_back(ghepDongCsv({
            d.maDon,
            d.maKhachHang,
            d.maSuat,
            d.ngayMua,
            d.gioMua,
            to_string(d.phanTramGiam),
            to_string(d.tongTien),
            to_string(d.tongDiemCong),
            noiDanhSachMaVe(d.danhSachMaVe)
            }));
    }

    vector<string> dongVe;
    dongVe.push_back("maVe,maDon,maSuat,maGhe,giaCoBan,phuThu,giaThucTra,diemCong,trangThai");
    for (size_t i = 0; i < khoVe.danhSach.size(); ++i) {
        const Ve& v = khoVe.danhSach[i];
        dongVe.push_back(ghepDongCsv({
            v.maVe,
            v.maDon,
            v.maSuat,
            v.maGhe,
            to_string(v.giaCoBan),
            to_string(v.phuThu),
            to_string(v.giaThucTra),
            to_string(v.diemCong),
            (v.trangThai == VE_DA_SU_DUNG) ? "DA_SU_DUNG" : "DA_PHAT_HANH"
            }));
    }

    // 2. Ghi ca 4 tap tin .tmp truoc khi doi ten
    string dichPhong = (dir / TEN_FILE_PHONG_CHIEU).string();
    string dichGhe = (dir / TEN_FILE_GHE).string();
    string dichDon = (dir / TEN_FILE_DON_HANG).string();
    string dichVe = (dir / TEN_FILE_VE).string();

    vector<pair<string, string>> capTamDich = {
        { dichPhong + ".tmp", dichPhong },
        { dichGhe + ".tmp", dichGhe },
        { dichDon + ".tmp", dichDon },
        { dichVe + ".tmp", dichVe }
    };

    auto xoaTam = [&]() {
        for (size_t i = 0; i < capTamDich.size(); ++i) {
            error_code ecTam;
            filesystem::remove(filesystem::path(capTamDich[i].first), ecTam);
        }
        };

    if (!ghiMotFileTam(capTamDich[0].first, dongPhong, lyDoLoi) ||
        !ghiMotFileTam(capTamDich[1].first, dongGhe, lyDoLoi) ||
        !ghiMotFileTam(capTamDich[2].first, dongDon, lyDoLoi) ||
        !ghiMotFileTam(capTamDich[3].first, dongVe, lyDoLoi)) {
        xoaTam();
        return false;
    }

    return thayTheBoFileAnToan(capTamDich, lyDoLoi);
}

bool docDuLieuDatVeCsv(
    const string& thuMuc,
    const vector<SuatChieu>& dsSuatChieu,
    KhoPhongChieu& khoPhong,
    KhoGheTheoSuat& khoGhe,
    KhoDonHang& khoDon,
    KhoVe& khoVe,
    string& lyDoLoi
) {
    lyDoLoi.clear();

    string thuMucChuan = boKhoangTrangGhe(thuMuc);
    if (thuMucChuan.empty()) {
        lyDoLoi = "Duong dan thu muc doc du lieu khong duoc de trong.";
        return false;
    }

    filesystem::path dir(thuMucChuan);

    // 1. Doc 4 bang CSV voi kiem tra tieu de va so cot
    vector<DongCsvCoSo> dongPhong;
    vector<DongCsvCoSo> dongGhe;
    vector<DongCsvCoSo> dongDon;
    vector<DongCsvCoSo> dongVe;

    if (!docBangCsvCoKiemHeader(
        (dir / TEN_FILE_PHONG_CHIEU).string(), TEN_FILE_PHONG_CHIEU,
        { "maPhong", "soHang", "soCot" }, dongPhong, lyDoLoi)) {
        return false;
    }
    if (!docBangCsvCoKiemHeader(
        (dir / TEN_FILE_GHE).string(), TEN_FILE_GHE,
        { "maPhong", "maGhe", "hang", "cot", "loaiGhe", "phuThu", "banDuoc" }, dongGhe, lyDoLoi)) {
        return false;
    }
    if (!docBangCsvCoKiemHeader(
        (dir / TEN_FILE_DON_HANG).string(), TEN_FILE_DON_HANG,
        { "maDon", "maKhachHang", "maSuat", "ngayMua", "gioMua",
          "phanTramGiam", "tongTien", "tongDiemCong", "danhSachMaVe" },
        dongDon, lyDoLoi)) {
        return false;
    }
    if (!docBangCsvCoKiemHeader(
        (dir / TEN_FILE_VE).string(), TEN_FILE_VE,
        { "maVe", "maDon", "maSuat", "maGhe", "giaCoBan",
          "phuThu", "giaThucTra", "diemCong", "trangThai" },
        dongVe, lyDoLoi)) {
        return false;
    }

    // 2. Nap phong chieu va so do ghe tren vung tam
    vector<string> thuTuPhong;
    unordered_map<string, PhongChieu> mapPhong;

    for (size_t i = 0; i < dongPhong.size(); ++i) {
        const DongCsvCoSo& r = dongPhong[i];
        string maPhong = boKhoangTrangGhe(r.cot[0]);
        int soHang = 0;
        int soCot = 0;

        if (maPhong.empty() || mapPhong.find(maPhong) != mapPhong.end()) {
            lyDoLoi = TEN_FILE_PHONG_CHIEU + " (dong " + to_string(r.soDong) +
                "): ma phong rong hoac bi trung: " + r.cot[0];
            return false;
        }
        if (!docSoInt(r.cot[1], soHang) || !docSoInt(r.cot[2], soCot) ||
            soHang <= 0 || soHang > 26 || soCot <= 0 ||
            soCot > numeric_limits<int>::max() / soHang) {
            lyDoLoi = TEN_FILE_PHONG_CHIEU + " (dong " + to_string(r.soDong) +
                "): kich thuoc phong khong hop le.";
            return false;
        }

        PhongChieu p;
        p.maPhong = maPhong;
        p.soHang = soHang;
        p.soCot = soCot;
        thuTuPhong.push_back(maPhong);
        mapPhong[maPhong] = p;
    }

    for (size_t i = 0; i < dongGhe.size(); ++i) {
        const DongCsvCoSo& r = dongGhe[i];
        string maPhong = boKhoangTrangGhe(r.cot[0]);
        unordered_map<string, PhongChieu>::iterator it = mapPhong.find(maPhong);
        if (it == mapPhong.end()) {
            lyDoLoi = TEN_FILE_GHE + " (dong " + to_string(r.soDong) +
                "): tham chieu phong khong ton tai: " + r.cot[0];
            return false;
        }

        int hang = 0;
        int cot = 0;
        int phuThu = 0;
        bool banDuoc = true;
        if (!docSoInt(r.cot[2], hang) || !docSoInt(r.cot[3], cot) ||
            !docSoInt(r.cot[5], phuThu) || !docBool01(r.cot[6], banDuoc)) {
            lyDoLoi = TEN_FILE_GHE + " (dong " + to_string(r.soDong) +
                "): gia tri so hoac co banDuoc khong hop le.";
            return false;
        }

        string loaiStr = boKhoangTrangGhe(r.cot[4]);
        LoaiGhe loai = GHE_THUONG;
        if (loaiStr == "VIP") {
            loai = GHE_VIP;
        }
        else if (loaiStr == "THUONG") {
            loai = GHE_THUONG;
        }
        else {
            lyDoLoi = TEN_FILE_GHE + " (dong " + to_string(r.soDong) +
                "): loaiGhe khong hop le (chi THUONG hoac VIP): " + r.cot[4];
            return false;
        }

        Ghe g;
        g.maGhe = boKhoangTrangGhe(r.cot[1]);
        g.hang = hang;
        g.cot = cot;
        g.loaiGhe = loai;
        g.phuThu = phuThu;
        g.banDuoc = banDuoc;
        it->second.danhSachGhe.push_back(g);
    }

    KhoPhongChieu tamPhong;
    for (size_t i = 0; i < thuTuPhong.size(); ++i) {
        if (!themPhongChieu(tamPhong, mapPhong[thuTuPhong[i]], lyDoLoi)) {
            lyDoLoi = TEN_FILE_GHE + ": " + lyDoLoi;
            return false;
        }
    }

    // 3. Nap ve tren vung tam
    KhoVe tamVe;
    for (size_t i = 0; i < dongVe.size(); ++i) {
        const DongCsvCoSo& r = dongVe[i];
        int giaCoBan = 0;
        int phuThu = 0;
        long long giaThucTra = 0;
        int diemCong = 0;
        if (!docSoInt(r.cot[4], giaCoBan) || !docSoInt(r.cot[5], phuThu) ||
            !docSoLongLong(r.cot[6], giaThucTra) || !docSoInt(r.cot[7], diemCong)) {
            lyDoLoi = TEN_FILE_VE + " (dong " + to_string(r.soDong) +
                "): gia tri tien hoac diem khong hop le.";
            return false;
        }

        string ttStr = boKhoangTrangGhe(r.cot[8]);
        TrangThaiVe tt = VE_DA_PHAT_HANH;
        if (ttStr == "DA_PHAT_HANH") {
            tt = VE_DA_PHAT_HANH;
        }
        else if (ttStr == "DA_SU_DUNG") {
            tt = VE_DA_SU_DUNG;
        }
        else {
            lyDoLoi = TEN_FILE_VE + " (dong " + to_string(r.soDong) +
                "): trangThai ve khong hop le: " + r.cot[8];
            return false;
        }

        Ve v;
        v.maVe = boKhoangTrangGhe(r.cot[0]);
        v.maDon = boKhoangTrangGhe(r.cot[1]);
        v.maSuat = boKhoangTrangGhe(r.cot[2]);
        v.maGhe = boKhoangTrangGhe(r.cot[3]);
        v.giaCoBan = giaCoBan;
        v.phuThu = phuThu;
        v.giaThucTra = giaThucTra;
        v.diemCong = diemCong;
        v.trangThai = tt;

        if (!themVe(tamVe, v, lyDoLoi)) {
            lyDoLoi = TEN_FILE_VE + " (dong " + to_string(r.soDong) + "): " + lyDoLoi;
            return false;
        }
    }

    // 4. Nap don hang tren vung tam
    KhoDonHang tamDon;
    for (size_t i = 0; i < dongDon.size(); ++i) {
        const DongCsvCoSo& r = dongDon[i];
        int phanTramGiam = 0;
        long long tongTien = 0;
        int tongDiemCong = 0;
        if (!docSoInt(r.cot[5], phanTramGiam) ||
            !docSoLongLong(r.cot[6], tongTien) ||
            !docSoInt(r.cot[7], tongDiemCong)) {
            lyDoLoi = TEN_FILE_DON_HANG + " (dong " + to_string(r.soDong) +
                "): giam gia, tong tien hoac diem khong hop le.";
            return false;
        }

        string ngayMua = boKhoangTrangGhe(r.cot[3]);
        string gioMua = boKhoangTrangGhe(r.cot[4]);
        if (!kiemTraNgayHopLe(ngayMua) || !kiemTraGioHopLe(gioMua)) {
            lyDoLoi = TEN_FILE_DON_HANG + " (dong " + to_string(r.soDong) +
                "): ngayMua hoac gioMua sai dinh dang (YYYY-MM-DD / HH:MM).";
            return false;
        }

        vector<string> dsMaVe;
        if (!tachDanhSachMaVe(r.cot[8], dsMaVe, lyDoLoi)) {
            lyDoLoi = TEN_FILE_DON_HANG + " (dong " + to_string(r.soDong) + "): " + lyDoLoi;
            return false;
        }

        DonHang d;
        d.maDon = boKhoangTrangGhe(r.cot[0]);
        d.maKhachHang = boKhoangTrangGhe(r.cot[1]);
        d.maSuat = boKhoangTrangGhe(r.cot[2]);
        d.ngayMua = ngayMua;
        d.gioMua = gioMua;
        d.phanTramGiam = phanTramGiam;
        d.tongTien = tongTien;
        d.tongDiemCong = tongDiemCong;
        d.danhSachMaVe = move(dsMaVe);

        if (!themDonHang(tamDon, d, lyDoLoi)) {
            lyDoLoi = TEN_FILE_DON_HANG + " (dong " + to_string(r.soDong) + "): " + lyDoLoi;
            return false;
        }
    }

    // 5. Anh xa maSuat -> maPhong de doi soat phu thu ghe cua ve
    unordered_map<string, string> suatSangPhong;
    for (size_t i = 0; i < dsSuatChieu.size(); ++i) {
        string maSuat = boKhoangTrangGhe(dsSuatChieu[i].maSuat);
        string maPhong = boKhoangTrangGhe(dsSuatChieu[i].maPhong);
        if (maSuat.empty()) {
            lyDoLoi = "Phat hien suat chieu co ma rong khi doi soat CSV.";
            return false;
        }
        if (suatSangPhong.find(maSuat) != suatSangPhong.end()) {
            lyDoLoi = "Trung ma suat chieu khi doi soat CSV: " + maSuat;
            return false;
        }
        suatSangPhong[maSuat] = maPhong;
    }

    // 6. Doi soat don-ve, gia/phu thu/diem tung ve va phat hien ve mo coi (DL-04, R2-RB04)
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

            unordered_map<string, string>::const_iterator itSuat = suatSangPhong.find(v->maSuat);
            if (itSuat == suatSangPhong.end()) {
                lyDoLoi = "Ve " + v->maVe + " tham chieu suat khong ton tai: " + v->maSuat;
                return false;
            }
            const PhongChieu* phong = timPhongTheoMa(tamPhong, itSuat->second);
            if (phong == nullptr) {
                lyDoLoi = "Suat " + v->maSuat + " tham chieu phong khong ton tai: " + itSuat->second;
                return false;
            }

            int hang = -1;
            int cot = -1;
            if (!phanTichMaGhe(v->maGhe, phong->soHang, phong->soCot, hang, cot)) {
                lyDoLoi = "Ve " + v->maVe + " co ma ghe ngoai so do phong " + phong->maPhong + ": " + v->maGhe;
                return false;
            }

            const Ghe& g = phong->danhSachGhe[static_cast<size_t>(hang) * static_cast<size_t>(phong->soCot) +
                static_cast<size_t>(cot)];
            if (v->phuThu != g.phuThu) {
                lyDoLoi = "Phu thu cua ve " + v->maVe + " khong khop cau hinh ghe " + g.maGhe;
                return false;
            }

            long long giaGoc = static_cast<long long>(v->giaCoBan) + static_cast<long long>(v->phuThu);
            if (giaGoc > numeric_limits<long long>::max() / 100LL) {
                lyDoLoi = "Gia tri tien cua ve " + v->maVe + " vuot qua pham vi.";
                return false;
            }
            long long giaKyVong = (giaGoc * static_cast<long long>(100 - d.phanTramGiam)) / 100LL;
            long long diemKyVong = giaKyVong / static_cast<long long>(SO_TIEN_MOI_DIEM);
            if (v->giaThucTra != giaKyVong || static_cast<long long>(v->diemCong) != diemKyVong) {
                lyDoLoi = "Gia thuc tra hoac diem cong cua ve " + v->maVe + " khong khop cong thuc R2-RB04.";
                return false;
            }

            if (tongTienKiem > numeric_limits<long long>::max() - v->giaThucTra ||
                tongDiemKiem > numeric_limits<int>::max() - v->diemCong) {
                lyDoLoi = "Tong tien hoac tong diem vuot qua pham vi o don " + d.maDon;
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
        lyDoLoi = "Phat hien ve khong thuoc don hang nao trong du lieu CSV.";
        return false;
    }

    // 7. Dung lai so do ghe tu danh sach ve nguon tren vung tam (DL-05, DL-07)
    KhoGheTheoSuat tamGhe;
    if (!dungLaiTrangThaiGheTuVe(tamGhe, tamPhong, dsSuatChieu, tamVe, lyDoLoi))
        return false;

    // 8. Chi thay the kho chinh sau khi moi kiem tra da hop le
    khoPhong = move(tamPhong);
    khoGhe = move(tamGhe);
    khoDon = move(tamDon);
    khoVe = move(tamVe);
    return true;
}