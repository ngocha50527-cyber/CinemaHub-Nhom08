#ifndef DONHANG_H
#define DONHANG_H

#include <string>
#include <vector>
using namespace std;

struct DonHang {
    string maDon;
    string maKhachHang;
    string maSuat;
    string ngayMua;
    string gioMua;
    int phanTramGiam = 0;
    long long tongTien = 0;
    int tongDiemCong = 0;
    vector<string> danhSachMaVe;
};

#endif