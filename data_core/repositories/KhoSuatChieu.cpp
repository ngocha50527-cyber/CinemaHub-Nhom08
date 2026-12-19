#include "dsa_core/repositories/KhoSuatChieu.h"
#include <utility>
#include "dsa_core/algorithms/Sort/SapXepLichChieu.h"
#include "dsa_core/algorithms/Search/TimKiemNhiPhan.h"
using namespace std;

bool taoChiMuc(const SuatChieu ds[], int n, BangBam &theoMa, vector<int> &theoGio, string &loi) {
    BangBam maMoi;
    if (!maMoi.dung(ds, n, loi)) return false;
    vector<int> gioMoi(n);
    for (int i = 0; i < n; i++) gioMoi[i] = i;
    sapXepLichChieu(ds, gioMoi.data(), n);
    // Công bố cả hai sau khi dựng xong, không lưu con trỏ vào kho.
    theoMa = move(maMoi);
    theoGio.swap(gioMoi);
    return true;
}

bool taoChiMuc(DuLieu &dl, string &loi) {
    return taoChiMuc(dl.suat, dl.soSuat, dl.theoMa, dl.theoGio, loi);
}

int viTriSuat(const DuLieu &dl, const string &ma) {
    return dl.theoMa.tim(dl.suat, ma);
}

int locSuat(const SuatChieu ds[], const int theoGio[], int n, const string &hienTai,
            const string &ngay, const string &tu, const string &den, const string &maPhim,
            int ketQua[]) {
    int dau = timBienTrai(ds, theoGio, n, ngay, tu);
    int dem = 0;
    // Duyệt từ biên trái. Khi chạm biên phải hoặc sang ngày khác thì dừng.
    for (int j = dau; j < n; j++) {
        int i = theoGio[j];
        const SuatChieu &s = ds[i];
        if (s.ngayChieu != ngay || s.gioBatDau >= den) break;
        if (!s.daCongBo || s.trangThai == "DA_HUY") continue;
        if (s.ngayChieu + " " + s.gioBatDau <= hienTai) continue;
        if (maPhim.empty() || s.maPhim == maPhim) ketQua[dem++] = i;
    }
    return dem;
}
