#ifndef VE_H
#define VE_H

#include <string>
using namespace std;

enum TrangThaiVe {
    VE_DA_PHAT_HANH,
    VE_DA_SU_DUNG
};

struct Ve {
    string maVe;
    string maDon;
    string maSuat;
    string maGhe;
    int giaCoBan = 0;
    int phuThu = 0;
    long long giaThucTra = 0;
    int diemCong = 0;
    TrangThaiVe trangThai = VE_DA_PHAT_HANH;
};

#endif
