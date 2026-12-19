#ifndef CINEMAHUB_SRC_DSA_CORE_ALGORITHMS_SEARCH_TIMKIEMNHIPHAN_H
#define CINEMAHUB_SRC_DSA_CORE_ALGORITHMS_SEARCH_TIMKIEMNHIPHAN_H

#include "dsa_core/models/SuatChieu.h"
using namespace std;

// MC2: tìm phần tử đầu tiên trong chỉ mục thời gian có lịch >= mốc nhập.
// Trả n nếu tất cả các suất đều sớm hơn mốc này.
inline int timBienTrai(const SuatChieu ds[], const int theoGio[], int n,
                       const string &ngay, const string &gio) {
    int trai = 0, phai = n;
    while (trai < phai) {
        int giua = (trai + phai) / 2;
        const SuatChieu &s = ds[theoGio[giua]];
        if (s.ngayChieu < ngay || (s.ngayChieu == ngay && s.gioBatDau < gio))
            trai = giua + 1;
        else
            phai = giua;
    }
    return trai;
}

#endif // CINEMAHUB_SRC_DSA_CORE_ALGORITHMS_SEARCH_TIMKIEMNHIPHAN_H
