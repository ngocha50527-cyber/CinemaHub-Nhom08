#ifndef CINEMAHUB_SRC_DSA_CORE_SERVICES_QUANLYPHIM_H
#define CINEMAHUB_SRC_DSA_CORE_SERVICES_QUANLYPHIM_H

#include "dsa_core/repositories/DuLieu.h"
using namespace std;

int timPhimTheoMa(const DuLieu &dl, string ma);
int timPhimTheoTen(const DuLieu &dl, string tuKhoa, int ketQua[]);
int timPhimTheoTheLoai(const DuLieu &dl, string tuKhoa, int ketQua[]);

// MC1 trả vị trí hoặc -1. MC2 trả số lượng hoặc -1 nếu đầu vào sai.
int timSuatChieuTheoMa(const DuLieu &dl, string ma);
int timSuatChieuTheoKhoangGio(const DuLieu &dl, string ngay, string tu, string den,
                             string maPhim, int ketQua[], string &loi);
bool kiemTraMoBan(const DuLieu &dl, int iSuat, string &loi);

bool kiemTraPhim(const Phim &p, string &loi);
bool themPhim(DuLieu &dl, const Phim &p, string &loi);
bool suaThongTinPhim(DuLieu &dl, const Phim &p, string &loi);

bool kiemTraTrungLich(const DuLieu &dl, const SuatChieu &s, int boQua, string &loi);
bool kiemTraSuat(const DuLieu &dl, const SuatChieu &s, int boQua, string &loi);
bool themSuatChieu(DuLieu &dl, SuatChieu s, string &loi);
bool suaSuatChieu(DuLieu &dl, SuatChieu s, string &loi);
bool huySuatChieu(DuLieu &dl, string ma, string &loi);
bool dongBan(DuLieu &dl, string ma, string &loi);

#endif // CINEMAHUB_SRC_DSA_CORE_SERVICES_QUANLYPHIM_H
