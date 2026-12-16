#include <fstream>
#include <sstream>
#include <string>

#include "DuLieuPhim.h"

using namespace std;

// 1. Tách các trường trong một dòng CSV
static vector<string> tachDong(string dong) {
    vector<string> cot;

    if (!dong.empty() && dong.back() == '\r')
        dong.pop_back();

    stringstream ss(dong);
    string giaTri;

    while (getline(ss, giaTri, ',')) {
        cot.push_back(giaTri);
    }

    return cot;
}

// 2. Chuyển chuỗi thành số nguyên dương
static bool docSoNguyen(string s, int& x) {
    stringstream ss(s);

    return (ss >> x) && ss.eof() && x > 0;
}

// 3. Khởi tạo danh sách phim

bool khoiTaoDanhSachPhim(
    vector<Phim>& danhSachPhim
) {
    ifstream file("data/phim.csv");

    // Kiểm tra mở file
    if (!file.is_open())
        return false;

    vector<Phim> tam;
    string dong;

    // Bỏ qua dòng tiêu đề
    if (!getline(file, dong))
        return false;

    // Đọc từng dòng dữ liệu
    while (getline(file, dong)) {

        vector<string> cot = tachDong(dong);

        // Một phim phải có 8 trường
        if (cot.size() != 8)
            return false;

        Phim p;

        p.maPhim = cot[0];
        p.tenPhim = cot[1];
        p.theLoai = cot[2];
        p.noiDung = cot[3];

        if (!docSoNguyen(cot[4], p.thoiLuong))
            return false;

        p.doTuoi = cot[5];
        p.ngayKhoiChieu = cot[6];

        // Xác định trạng thái phim
        if (cot[7] == "DANG_CHIEU")
            p.trangThai = DANG_CHIEU;

        else if (cot[7] == "SAP_CHIEU")
            p.trangThai = SAP_CHIEU;

        else if (cot[7] == "NGUNG_CHIEU")
            p.trangThai = NGUNG_CHIEU;

        else
            return false;

        // Thêm phim vào danh sách tạm
        tam.push_back(p);
    }

    // Kiểm tra đủ dữ liệu mẫu
    if (!file.eof() || tam.size() != 22)
        return false;

    // Cập nhật danh sách chính thức
    danhSachPhim = tam;

    return true;
}
// 4. Khởi tạo danh sách suất chiếu

bool khoiTaoLichChieu(
    vector<SuatChieu>& danhSachSuatChieu
) {
    ifstream file("data/suat_chieu.csv");

    if (!file.is_open())
        return false;

    vector<SuatChieu> tam;
    string dong;

    // Bỏ qua dòng tiêu đề
    if (!getline(file, dong))
        return false;

    while (getline(file, dong)) {

        vector<string> cot = tachDong(dong);

        // Một suất có 10 trường dữ liệu
        if (cot.size() != 10)
            return false;

        SuatChieu s;

        s.maSuat = cot[0];
        s.maPhim = cot[1];
        s.maPhong = cot[2];

        s.ngayChieu = cot[3];
        s.gioBatDau = cot[4];

        s.ngayKetThuc = cot[5];
        s.gioKetThuc = cot[6];

        // Chuyển giá vé sang số nguyên
        if (!docSoNguyen(cot[7], s.giaVe))
            return false;

        // Kiểm tra trạng thái công bố
        if (cot[8] != "0" && cot[8] != "1")
            return false;

        s.daCongBo = (cot[8] == "1");

        // Kiểm tra trạng thái suất
        if (cot[9] == "MO_BAN")
            s.trangThai = MO_BAN;

        else if (cot[9] == "DONG_BAN")
            s.trangThai = DONG_BAN;

        else if (cot[9] == "DA_HUY")
            s.trangThai = DA_HUY;

        else
            return false;

        tam.push_back(s);
    }

    // Kiểm tra đủ 189 suất
    if (!file.eof() || tam.size() != 189)
        return false;

    danhSachSuatChieu = tam;

    return true;
}
