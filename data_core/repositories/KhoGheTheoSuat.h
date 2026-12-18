#ifndef KHOGHETHEOSUAT_H
#define KHOGHETHEOSUAT_H

#include <string>
#include <unordered_map>
#include <vector>
#include "../models/SuatChieu.h"
#include "../structures/MaTranGhe.h"
#include "KhoPhongChieu.h"
#include "KhoVe.h"
using namespace std;

// KHO SO DO GHE THEO SUAT (CAP PHAT THEO NHU CAU, KHONG NHAP TAY GHE DA BAN)
struct KhoGheTheoSuat {
    unordered_map<string, MaTranGhe> bangGhe;
};

const MaTranGhe* layMaTranGhe(const KhoGheTheoSuat& kho, const string& maSuat);

// Dung lai toan bo trang thai ghe tu danh sach ve nguon tren vung tam (DL-05, DL-07)
bool dungLaiTrangThaiGheTuVe(
    KhoGheTheoSuat& khoGhe,
    const KhoPhongChieu& khoPhong,
    const vector<SuatChieu>& dsSuatChieu,
    const KhoVe& khoVe,
    string& lyDoLoi
);

#endif