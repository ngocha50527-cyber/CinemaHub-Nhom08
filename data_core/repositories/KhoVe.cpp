#include "KhoVe.h"

#include "../structures/MaTranGhe.h"

static bool tachSoThuTuMaVe(const string& maVe, long long& soThuTu) {
    // DL-01: V + 6 chu so (vi du: V000001)
    if (maVe.size() != 7 || maVe[0] != 'V')
        return false;

    long long giaTri = 0;
    for (size_t i = 1; i < maVe.size(); ++i) {
        if (maVe[i] < '0' || maVe[i] > '9')
            return false;
        giaTri = giaTri * 10 + (maVe[i] - '0');
    }

    soThuTu = giaTri;
    return true;
}

static bool chiChuaChuHoaHoacSo(const string& s) {
    if (s.empty())
        return false;
    for (size_t i = 0; i < s.size(); ++i) {
        bool laChuHoa = (s[i] >= 'A' && s[i] <= 'Z');
        bool laSo = (s[i] >= '0' && s[i] <= '9');
        if (!laChuHoa && !laSo)
            return false;
    }
    return true;
}

static string taoKhoaSuatGhe(const string& maSuat, const string& maGhe) {
    return maSuat + "|" + maGhe;
}

bool themVe(KhoVe& kho, const Ve& ve, string& lyDoLoi) {
    lyDoLoi.clear();

    string maVeChuan = boKhoangTrangGhe(ve.maVe);
    long long soThuTu = 0;
    if (!tachSoThuTuMaVe(maVeChuan, soThuTu) || soThuTu <= 0) {
        lyDoLoi = "Ma ve khong dung dinh dang Vxxxxxx: " + ve.maVe;
        return false;
    }

    if (kho.chiMucMaVe.find(maVeChuan) != kho.chiMucMaVe.end()) {
        lyDoLoi = "Ma ve da ton tai: " + maVeChuan;
        return false;
    }

    string maDonChuan = boKhoangTrangGhe(ve.maDon);
    string maSuatChuan = boKhoangTrangGhe(ve.maSuat);
    string maGheChuan = boKhoangTrangGhe(ve.maGhe);

    if (maDonChuan.empty() || !chiChuaChuHoaHoacSo(maSuatChuan) ||
        !chiChuaChuHoaHoacSo(maGheChuan)) {
        lyDoLoi = "Thong tin ma don, ma suat hoac ma ghe cua ve khong hop le.";
        return false;
    }

    if (ve.giaCoBan < 0 || ve.phuThu < 0 || ve.giaThucTra < 0 || ve.diemCong < 0) {
        lyDoLoi = "Gia ve, phu thu hoac diem cong khong duoc am: " + maVeChuan;
        return false;
    }

    string khoaCap = taoKhoaSuatGhe(maSuatChuan, maGheChuan);
    if (kho.tapCapSuatGhe.find(khoaCap) != kho.tapCapSuatGhe.end()) {
        lyDoLoi = "Trung cap (maSuat, maGhe): " + maSuatChuan + " - " + maGheChuan;
        return false;
    }

    Ve veChuan = ve;
    veChuan.maVe = maVeChuan;
    veChuan.maDon = maDonChuan;
    veChuan.maSuat = maSuatChuan;
    veChuan.maGhe = maGheChuan;

    size_t viTriMoi = kho.danhSach.size();
    kho.danhSach.push_back(veChuan);
    bool daThemChiMuc = false;
    try {
        kho.chiMucMaVe[maVeChuan] = viTriMoi;
        daThemChiMuc = true;
        kho.tapCapSuatGhe.insert(khoaCap);
    }
    catch (...) {
        if (daThemChiMuc)
            kho.chiMucMaVe.erase(maVeChuan);
        kho.danhSach.pop_back();
        throw;
    }

    if (soThuTu > kho.soThuTuLonNhat)
        kho.soThuTuLonNhat = soThuTu;

    return true;
}

const Ve* timVeTheoMa(const KhoVe& kho, const string& maVe) {
    string maChuan = boKhoangTrangGhe(maVe);
    unordered_map<string, size_t>::const_iterator it = kho.chiMucMaVe.find(maChuan);
    if (it == kho.chiMucMaVe.end())
        return nullptr;
    return &kho.danhSach[it->second];
}

bool daTonTaiCapSuatGhe(const KhoVe& kho, const string& maSuat, const string& maGhe) {
    string maSuatChuan = boKhoangTrangGhe(maSuat);
    string maGheChuan = boKhoangTrangGhe(maGhe);
    return kho.tapCapSuatGhe.find(taoKhoaSuatGhe(maSuatChuan, maGheChuan)) !=
        kho.tapCapSuatGhe.end();
}

string taoMaVeTuSoThuTu(long long soThuTu) {
    if (soThuTu <= 0 || soThuTu > 999999)
        return "";

    string chuoiSo = to_string(soThuTu);
    return "V" + string(6 - chuoiSo.size(), '0') + chuoiSo;
}

void hoanTacVeCuoiKhiLoiGhi(KhoVe& kho, long long soThuTuCu) {
    if (kho.danhSach.empty())
        return;

    const Ve& veCuoi = kho.danhSach.back();
    kho.tapCapSuatGhe.erase(taoKhoaSuatGhe(veCuoi.maSuat, veCuoi.maGhe));
    kho.chiMucMaVe.erase(veCuoi.maVe);
    kho.danhSach.pop_back();
    kho.soThuTuLonNhat = soThuTuCu;
}