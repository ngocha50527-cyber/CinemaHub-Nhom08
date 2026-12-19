#include "dsa_core/repositories/KhoPhim.h"
#include "dsa_core/TienIch.h"
using namespace std;

int viTriPhim(const DuLieu &dl, const string &ma) {
    for (int i = 0; i < dl.soPhim; i++)
        if (dl.phim[i].maPhim == ma) return i;
    return -1;
}

// Chỉ bỏ dấu khi tìm kiếm. Tên gốc vẫn được giữ để in lên màn hình.
// Ví dụ, gõ "duong" vẫn tìm được "Đường chân trời".
static string boDau(string s) {
    const string nhom[] = {
        "àáảãạăằắẳẵặâầấẩẫậÀÁẢÃẠĂẰẮẲẴẶÂẦẤẨẪẬ", "đĐ",
        "èéẻẽẹêềếểễệÈÉẺẼẸÊỀẾỂỄỆ", "ìíỉĩịÌÍỈĨỊ",
        "òóỏõọôồốổỗộơờớởỡợÒÓỎÕỌÔỒỐỔỖỘƠỜỚỞỠỢ",
        "ùúủũụưừứửữựÙÚỦŨỤƯỪỨỬỮỰ", "ỳýỷỹỵỲÝỶỸỴ"
    };
    const string thayThe = "adeiouy";
    string ketQua;
    s = vietThuong(s);
    for (int i = 0; i < (int)s.size(); ) {
        // Một chữ tiếng Việt có dấu chiếm 2 hoặc 3 byte UTF-8.
        unsigned char dau = s[i];
        int doDai = 1;
        if (dau >= 240) doDai = 4;
        else if (dau >= 224) doDai = 3;
        else if (dau >= 192) doDai = 2;
        string chu = s.substr(i, doDai);
        for (int j = 0; j < 7; j++) {
            if (nhom[j].find(chu) != string::npos) {
                chu = thayThe[j];
                break;
            }
        }
        ketQua += chu;
        i += doDai;
    }
    return ketQua;
}

int locPhim(const DuLieu &dl, string tuKhoa, bool theoTen, int ketQua[]) {
    tuKhoa = boDau(catKhoangTrang(tuKhoa));
    int n = 0;
    if (tuKhoa.empty()) return 0;
    for (int i = 0; i < dl.soPhim; i++) {
        string chuoi = theoTen ? dl.phim[i].tenPhim : dl.phim[i].theLoai;
        if (boDau(chuoi).find(tuKhoa) != string::npos)
            ketQua[n++] = i;
    }
    return n;
}
