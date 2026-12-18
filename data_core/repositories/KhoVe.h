#ifndef KHOVE_H
#define KHOVE_H

#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include "../models/Ve.h"
using namespace std;

// KHO VE DIEN TU (BAO DAM DUY NHAT maVe VA CAP (maSuat, maGhe) THEO DL-05)
struct KhoVe {
    vector<Ve> danhSach;
    unordered_map<string, size_t> chiMucMaVe;
    unordered_set<string> tapCapSuatGhe;
    long long soThuTuLonNhat = 0;   // Sinh ma Vxxxxxx tu max + 1 (R2-RB05)
};

bool themVe(KhoVe& kho, const Ve& ve, string& lyDoLoi);
const Ve* timVeTheoMa(const KhoVe& kho, const string& maVe);
bool daTonTaiCapSuatGhe(const KhoVe& kho, const string& maSuat, const string& maGhe);
string taoMaVeTuSoThuTu(long long soThuTu);
// Chi dung noi bo de hoan tac khi ghi giao dich that bai (R2-RB06), KHONG dung de huy ve
void hoanTacVeCuoiKhiLoiGhi(KhoVe& kho, long long soThuTuCu);

#endif