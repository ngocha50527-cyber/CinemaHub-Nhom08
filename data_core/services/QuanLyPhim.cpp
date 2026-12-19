#include "dsa_core/services/QuanLyPhim.h"
#include "dsa_core/services/QuanLyDatVe.h"
#include "dsa_core/repositories/KhoPhim.h"
#include "dsa_core/repositories/KhoSuatChieu.h"
#include "dsa_core/TienIch.h"
#include "persistence/LuuTru.h"
#include <utility>
using namespace std;

// 1. Tìm phim và lịch chiếu
int timPhimTheoMa(const DuLieu &dl, string ma) {
    return viTriPhim(dl, catKhoangTrang(ma));
}

int timPhimTheoTen(const DuLieu &dl, string tuKhoa, int ketQua[]) {
    return locPhim(dl, tuKhoa, true, ketQua);
}

int timPhimTheoTheLoai(const DuLieu &dl, string tuKhoa, int ketQua[]) {
    return locPhim(dl, tuKhoa, false, ketQua);
}

int timSuatChieuTheoMa(const DuLieu &dl, string ma) {
    ma = catKhoangTrang(ma);
    if (!maHopLe(ma, "SC", 3)) return -1;
    return viTriSuat(dl, ma);
}

int timSuatChieuTheoKhoangGio(const DuLieu &dl, string ngay, string tu, string den,
                             string maPhim, int ketQua[], string &loi) {
    maPhim = catKhoangTrang(maPhim);
    loi = "";
    if (!ngayHopLe(ngay)) loi = "Ngày chiếu không hợp lệ.";
    else if (!gioHopLe(tu) || (den != "24:00" && !gioHopLe(den)))
        loi = "Giờ phải ở dạng HH:MM, chỉ dùng 24:00 cho mốc cuối.";
    else if (tu > den) loi = "Giờ bắt đầu không được sau giờ kết thúc.";
    else if (!maPhim.empty() && timPhimTheoMa(dl, maPhim) < 0)
        loi = "Không tìm thấy mã phim " + maPhim + ".";
    if (!loi.empty()) return -1;
    return locSuat(dl.suat, dl.theoGio.data(), dl.soSuat, dl.hienTai, ngay, tu, den, maPhim, ketQua);
}

bool kiemTraMoBan(const DuLieu &dl, int iSuat, string &loi) {
    if (iSuat < 0 || iSuat >= dl.soSuat) {
        loi = "Không tìm thấy suất chiếu.";
        return false;
    }
    const SuatChieu &s = dl.suat[iSuat];
    loi = "";
    if (s.trangThai == "DA_HUY") loi = "Đã hủy";
    else if (!s.daCongBo) loi = "Chưa công bố";
    else if (s.ngayChieu + " " + s.gioBatDau <= dl.hienTai) loi = "Đã bắt đầu";
    else if (s.trangThai != "MO_BAN") loi = "Đóng bán";
    else if (demGheTrong(dl, iSuat) <= 0) loi = "Hết vé";
    return loi.empty();
}

// 2. Thêm, sửa phim
bool kiemTraPhim(const Phim &p, string &loi) {
    loi = "";
    if (!maHopLe(p.maPhim, "P", 3)) loi = "Mã phim phải có dạng P001.";
    else if (catKhoangTrang(p.tenPhim).empty()) loi = "Thiếu tên phim.";
    else if (catKhoangTrang(p.theLoai).empty()) loi = "Thiếu thể loại.";
    else if (catKhoangTrang(p.noiDung).empty()) loi = "Thiếu nội dung phim.";
    else if (p.thoiLuong <= 0) loi = "Thời lượng phải là số phút dương.";
    else if (p.doTuoi != "P" && p.doTuoi != "K" && p.doTuoi != "T13" &&
             p.doTuoi != "T16" && p.doTuoi != "T18") loi = "Phân loại tuổi không hợp lệ.";
    else if (!ngayHopLe(p.ngayKhoiChieu)) loi = "Ngày khởi chiếu không hợp lệ.";
    else if (p.trangThai != "DANG_CHIEU" && p.trangThai != "SAP_CHIEU" &&
             p.trangThai != "NGUNG_CHIEU") loi = "Trạng thái phim không hợp lệ.";
    return loi.empty();
}

bool themPhim(DuLieu &dl, const Phim &p, string &loi) {
    if (!kiemTraPhim(p, loi)) return false;
    if (dl.soPhim >= MAX_PHIM) loi = "Danh sách phim đã đầy.";
    else if (timPhimTheoMa(dl, p.maPhim) >= 0) loi = "Mã phim đã tồn tại.";
    if (!loi.empty()) return false;

    dl.phim[dl.soPhim++] = p;
    if (luuDuLieu(dl, loi)) return true;
    dl.soPhim--;
    return false;
}

bool suaThongTinPhim(DuLieu &dl, const Phim &p, string &loi) {
    if (!kiemTraPhim(p, loi)) return false;
    int i = timPhimTheoMa(dl, p.maPhim);
    if (i < 0) {
        loi = "Không tìm thấy mã phim.";
        return false;
    }
    Phim cu = dl.phim[i];
    for (int j = 0; j < dl.soSuat; j++) {
        const SuatChieu &s = dl.suat[j];
        if (s.maPhim != p.maPhim) continue;
        if (p.thoiLuong != cu.thoiLuong) loi = "Không đổi thời lượng phim đã có lịch.";
        else if (s.trangThai != "DA_HUY" && p.ngayKhoiChieu > s.ngayChieu)
            loi = "Ngày khởi chiếu muộn hơn lịch đã xếp.";
        else if (s.trangThai != "DA_HUY" && p.trangThai == "NGUNG_CHIEU" &&
                 s.ngayChieu + " " + s.gioBatDau > dl.hienTai)
            loi = "Không thể ngừng phim còn lịch tương lai.";
        else if (p.tenPhim != cu.tenPhim && demGheDaBan(dl, j) > 0)
            loi = "Không đổi tên phim đã bán vé.";
        if (!loi.empty()) return false;
    }
    dl.phim[i] = p;
    if (luuDuLieu(dl, loi)) return true;
    dl.phim[i] = cu;
    return false;
}

// 3. Kiểm tra giờ chiếu, phòng và 15 phút dọn phòng
bool kiemTraTrungLich(const DuLieu &dl, const SuatChieu &s, int boQua, string &loi) {
    if (s.trangThai == "DA_HUY") return false;
    int dau = doiRaPhut(s.gioBatDau);
    int cuoi = doiRaPhut(s.gioKetThuc) + 15;
    if (s.ngayKetThuc != s.ngayChieu) cuoi += 1440;

    // Suất cuối dọn xong trước 00:30, hôm sau sớm nhất 09:00 mới có suất.
    // Vì vậy chỉ những suất bắt đầu cùng ngày mới có thể chồng nhau.
    for (int i = 0; i < dl.soSuat; i++) {
        const SuatChieu &t = dl.suat[i];
        if (i == boQua || t.trangThai == "DA_HUY" || t.maPhong != s.maPhong ||
            t.ngayChieu != s.ngayChieu) continue;
        if (!gioHopLe(t.gioBatDau) || !gioHopLe(t.gioKetThuc)) continue;
        int dauKhac = doiRaPhut(t.gioBatDau);
        int cuoiKhac = doiRaPhut(t.gioKetThuc) + 15;
        if (t.ngayKetThuc != t.ngayChieu) cuoiKhac += 1440;
        if (dau < cuoiKhac && dauKhac < cuoi) {
            loi = "Trùng lịch " + t.maSuat + " tại " + t.maPhong + " (tính cả 15 phút dọn phòng).";
            return true;
        }
    }
    return false;
}

// Tính giờ kết thúc cho quản trị, đồng thời dùng để đối chiếu khi đọc tệp.
static bool tinhKetThuc(const DuLieu &dl, SuatChieu &s, string &loi) {
    int i = timPhimTheoMa(dl, s.maPhim);
    loi = "";
    if (i < 0 || dl.phim[i].maPhim != s.maPhim) loi = "Mã phim không tồn tại.";
    else if (!ngayHopLe(s.ngayChieu)) loi = "Ngày chiếu không hợp lệ.";
    else if (!gioHopLe(s.gioBatDau) || s.gioBatDau < "09:00")
        loi = "Giờ bắt đầu phải hợp lệ và từ 09:00.";
    if (!loi.empty()) return false;

    int dau = doiRaPhut(s.gioBatDau);
    int thoiLuong = dl.phim[i].thoiLuong;
    if (thoiLuong <= 0 || thoiLuong > 1440 + 30 - 15 - dau) {
        loi = "Phim và 15 phút dọn phòng phải xong trước hoặc đúng 00:30 hôm sau.";
        return false;
    }
    int cuoi = dau + thoiLuong;
    s.gioKetThuc = doiRaGio(cuoi);
    s.ngayKetThuc = cuoi >= 1440 ? ngayKeTiep(s.ngayChieu) : s.ngayChieu;
    if (!ngayHopLe(s.ngayKetThuc)) loi = "Ngày kết thúc ngoài phạm vi hỗ trợ.";
    return loi.empty();
}

bool kiemTraSuat(const DuLieu &dl, const SuatChieu &s, int boQua, string &loi) {
    SuatChieu dung = s;
    if (!tinhKetThuc(dl, dung, loi)) return false;
    const Phim &p = dl.phim[timPhimTheoMa(dl, s.maPhim)];
    if (!maHopLe(s.maSuat, "SC", 3)) loi = "Mã suất phải là SC và ít nhất 3 chữ số.";
    else if (!maHopLe(s.maPhong, "R", 2) || timPhongTheoMa(dl, s.maPhong) < 0)
        loi = "Mã phòng không tồn tại.";
    else if (s.ngayKetThuc != dung.ngayKetThuc || s.gioKetThuc != dung.gioKetThuc)
        loi = "Ngày hoặc giờ kết thúc sai thời lượng phim.";
    else if (s.giaVe < 65000 || s.giaVe > 90000) loi = "Giá phải từ 65.000 đến 90.000 đ.";
    else if (s.trangThai != "MO_BAN" && s.trangThai != "DONG_BAN" && s.trangThai != "DA_HUY")
        loi = "Trạng thái suất không hợp lệ.";
    else if (s.trangThai != "DA_HUY" && s.ngayChieu < p.ngayKhoiChieu)
        loi = "Suất chiếu trước ngày khởi chiếu.";
    else if (s.trangThai != "DA_HUY" && p.trangThai == "NGUNG_CHIEU" &&
             s.ngayChieu + " " + s.gioBatDau > dl.hienTai)
        loi = "Phim đã ngừng chiếu.";
    if (!loi.empty()) return false;
    for (int i = 0; i < dl.soSuat; i++) {
        if (i != boQua && s.maSuat == dl.suat[i].maSuat) {
            loi = "Mã suất đã được dùng.";
            return false;
        }
    }
    return !kiemTraTrungLich(dl, s, boQua, loi);
}

// 4. Ghi một thay đổi và đồng bộ cả hai chỉ mục
static bool ghiSuat(DuLieu &dl, int i, const SuatChieu &s, string &loi) {
    bool themMoi = i == dl.soSuat;
    SuatChieu cu = {};
    if (themMoi) dl.soSuat++;
    else cu = dl.suat[i];
    dl.suat[i] = s;
    BangBam maCu = move(dl.theoMa);
    vector<int> gioCu = move(dl.theoGio);
    if (taoChiMuc(dl, loi) && luuDuLieu(dl, loi)) return true;

    // Hoàn tác cả kho và hai chỉ mục, giữ thông báo lỗi ban đầu.
    if (themMoi) dl.soSuat--;
    else dl.suat[i] = cu;
    dl.theoMa = move(maCu);
    dl.theoGio = move(gioCu);
    return false;
}

static bool chuanBiSuat(const DuLieu &dl, SuatChieu &s, int boQua, string &loi) {
    if (!tinhKetThuc(dl, s, loi) || !kiemTraSuat(dl, s, boQua, loi)) return false;
    if (s.ngayChieu + " " + s.gioBatDau <= dl.hienTai) loi = "Chỉ xếp lịch trong tương lai.";
    else if (s.trangThai == "DA_HUY") loi = "Hãy dùng chức năng hủy suất.";
    return loi.empty();
}

bool themSuatChieu(DuLieu &dl, SuatChieu s, string &loi) {
    if (dl.soSuat >= MAX_SUAT) {
        loi = "Danh sách suất đã đầy.";
        return false;
    }
    if (!chuanBiSuat(dl, s, -1, loi)) return false;
    return ghiSuat(dl, dl.soSuat, s, loi);
}

static int timSuatCanSua(const DuLieu &dl, string ma, bool chiDongBan, string &loi) {
    int i = timSuatChieuTheoMa(dl, ma);
    loi = "";
    if (i < 0) loi = "Không tìm thấy mã suất.";
    else if (dl.suat[i].trangThai == "DA_HUY") loi = "Suất đã bị hủy.";
    else if (dl.suat[i].ngayChieu + " " + dl.suat[i].gioBatDau <= dl.hienTai)
        loi = "Suất đã bắt đầu.";
    else if (!chiDongBan && demGheDaBan(dl, i) > 0)
        loi = "Suất đã bán vé, chỉ có thể đóng bán.";
    return loi.empty() ? i : -1;
}

bool suaSuatChieu(DuLieu &dl, SuatChieu s, string &loi) {
    int i = timSuatCanSua(dl, s.maSuat, false, loi);
    if (i < 0 || !chuanBiSuat(dl, s, i, loi)) return false;
    return ghiSuat(dl, i, s, loi);
}

bool huySuatChieu(DuLieu &dl, string ma, string &loi) {
    int i = timSuatCanSua(dl, ma, false, loi);
    if (i < 0) return false;
    SuatChieu s = dl.suat[i];
    s.trangThai = "DA_HUY";
    return ghiSuat(dl, i, s, loi);
}

bool dongBan(DuLieu &dl, string ma, string &loi) {
    int i = timSuatCanSua(dl, ma, true, loi);
    if (i < 0) return false;
    SuatChieu s = dl.suat[i];
    s.trangThai = "DONG_BAN";
    return ghiSuat(dl, i, s, loi);
}
