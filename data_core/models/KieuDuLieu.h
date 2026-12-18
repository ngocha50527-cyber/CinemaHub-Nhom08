#ifndef KIEUDULIEU_H
#define KIEUDULIEU_H

#include <string>
using namespace std;

inline const string NGAY_MAC_DINH = "2026-12-05";
inline const string GIO_MAC_DINH = "08:00";

const int PHU_THU_GHE_VIP = 20000;
const int SO_TIEN_MOI_DIEM = 10000;
const int THOI_GIAN_DON_PHONG_PHUT = 15;

struct ThoiDiem {
    string ngay = NGAY_MAC_DINH;
    string gio = GIO_MAC_DINH;

    string khoaSoSanh() const {
        return ngay + " " + gio;
    }
};

#endif
