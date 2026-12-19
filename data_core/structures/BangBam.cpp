#include "dsa_core/structures/BangBam.h"
#include <cstdint>
#include <utility>
using namespace std;

int BangBam::ngan(const string &ma) const {
    if (dau.empty()) return -1;
    // FNV-1a trên toàn bộ mã, bao gồm các số 0 ở đầu.
    uint32_t giaTri = 2166136261u;
    for (unsigned char kyTu : ma) giaTri = (giaTri ^ kyTu) * 16777619u;
    return int(giaTri % dau.size());
}

int BangBam::tim(const SuatChieu ds[], const string &ma) const {
    int b = ngan(ma);
    if (b < 0 || ma.empty()) return -1;
    for (int i = dau[b]; i >= 0; i = ke[i])
        if (ds[i].maSuat == ma) return i;
    return -1;
}

bool BangBam::dung(const SuatChieu ds[], int n, string &loi, int soNgan) {
    loi.clear();
    if (n < 0 || soNgan < 0) {
        loi = "Kích thước bảng băm không hợp lệ.";
        return false;
    }
    BangBam tam;
    tam.dau.assign(soNgan ? soNgan : n + n / 2 + 1, -1);
    tam.ke.resize(n);
    for (int i = 0; i < n; i++) {
        const string &ma = ds[i].maSuat;
        if (ma.empty()) {
            loi = "Mã suất rỗng ở dòng " + to_string(i + 1);
            return false;
        }
        int b = tam.ngan(ma), dai = 1;
        for (int j = tam.dau[b]; j >= 0; j = tam.ke[j]) {
            if (ds[j].maSuat == ma) {
                loi = "Trùng mã suất " + ma;
                return false;
            }
            dai++;
        }
        tam.ke[i] = tam.dau[b];
        tam.dau[b] = i;
        if (dai > tam.chuoiDaiNhat) tam.chuoiDaiNhat = dai;
    }
    *this = move(tam);
    return true;
}

double BangBam::heSoTai() const {
    return dau.empty() ? 0.0 : double(ke.size()) / dau.size();
}
