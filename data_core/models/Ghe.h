#ifndef GHE_H
#define GHE_H

#include <string>
using namespace std;

enum LoaiGhe {
    GHE_THUONG,
    GHE_VIP
};

enum TrangThaiGhe {
    GHE_TRONG,
    GHE_DA_BAN,
    GHE_KHONG_BAN
};

struct Ghe {
    string maGhe;
    int hang = 0;
    int cot = 0;
    LoaiGhe loaiGhe = GHE_THUONG;
    int phuThu = 0;
    bool banDuoc = true;
};

#endif
