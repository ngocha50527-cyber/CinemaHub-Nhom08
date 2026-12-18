#ifndef KHOPHONGCHIEU_H
#define KHOPHONGCHIEU_H

#include <string>
#include <unordered_map>
#include <vector>
#include "../models/PhongChieu.h"
using namespace std;

// KHO PHONG CHIEU (TRA CUU O(1) KY VONG THEO MA PHONG)
struct KhoPhongChieu {
    vector<PhongChieu> danhSach;
    unordered_map<string, size_t> chiMucMaPhong;
};

bool themPhongChieu(KhoPhongChieu& kho, const PhongChieu& phong, string& lyDoLoi);
const PhongChieu* timPhongTheoMa(const KhoPhongChieu& kho, const string& maPhong);

#endif