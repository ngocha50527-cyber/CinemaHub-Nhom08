#ifndef PHONGCHIEU_H
#define PHONGCHIEU_H

#include <string>
#include <vector>
#include "Ghe.h"
using namespace std;

struct PhongChieu {
    string maPhong;
    int soHang = 0;
    int soCot = 0;
    vector<Ghe> danhSachGhe;
};

#endif
