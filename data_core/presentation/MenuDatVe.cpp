#include "MenuDatVe.h"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <limits>
#include <vector>
#include "../models/Ghe.h"
#include "../structures/MaTranGhe.h"

static bool docDongAnToan(string& dong) {
    if (!getline(cin, dong))
        return false;
    if (!dong.empty() && dong.back() == '\r')
        dong.pop_back();
    return true;
}

static bool docSoNguyenTrongKhoang(const string& thongBao, int nhoNhat, int lonNhat, int& ketQua) {
    while (true) {
        cout << thongBao;
        string dong;
        if (!docDongAnToan(dong)) {
            cout << "\n[Thong bao] Ket thuc dau vao. Huy thao tac an toan.\n";
            return false;
        }

        string s = boKhoangTrangGhe(dong);
        if (s.empty()) {
            cout << "[Loi] Khong duoc de trong. Vui long nhap lai.\n";
            continue;
        }

        bool hopLe = true;
        long long giaTri = 0;
        for (size_t i = 0; i < s.size(); ++i) {
            if (s[i] < '0' || s[i] > '9') {
                hopLe = false;
                break;
            }
            giaTri = giaTri * 10 + (s[i] - '0');
            if (giaTri > numeric_limits<int>::max()) {
                hopLe = false;
                break;
            }
        }

        if (!hopLe || giaTri < nhoNhat || giaTri > lonNhat) {
            cout << "[Loi] Vui long nhap so nguyen tu " << nhoNhat << " den " << lonNhat << ".\n";
            continue;
        }

        ketQua = static_cast<int>(giaTri);
        return true;
    }
}

static string dinhDangTien(long long tien) {
    bool am = (tien < 0);
    unsigned long long triTuyetDoi = am
        ? static_cast<unsigned long long>(-(tien + 1)) + 1ULL
        : static_cast<unsigned long long>(tien);
    string s = to_string(triTuyetDoi);
    string kq;
    int dem = 0;

    for (size_t i = s.size(); i > 0; --i) {
        if (dem == 3) {
            kq.push_back('.');
            dem = 0;
        }
        kq.push_back(s[i - 1]);
        ++dem;
    }

    if (am)
        kq.push_back('-');
    reverse(kq.begin(), kq.end());
    return kq;
}

static string dinhDangNgay(const string& iso) {
    if (iso.size() != 10 || iso[4] != '-' || iso[7] != '-')
        return iso;
    return iso.substr(8, 2) + "/" + iso.substr(5, 2) + "/" + iso.substr(0, 4);
}

static void veSoDoGhe(
    const MaTranGhe& mt,
    const PhongChieu& phong,
    const vector<string>& dsGheChonTam
) {
    size_t tongViTri = static_cast<size_t>(mt.soHang) * static_cast<size_t>(mt.soCot);
    vector<unsigned char> dangChon(tongViTri, 0);

    for (size_t i = 0; i < dsGheChonTam.size(); ++i) {
        int h = -1;
        int c = -1;
        if (phanTichMaGhe(dsGheChonTam[i], mt.soHang, mt.soCot, h, c)) {
            dangChon[static_cast<size_t>(h) * static_cast<size_t>(mt.soCot) + static_cast<size_t>(c)] = 1;
        }
    }

    cout << "\n                === MAN HINH CHIEU ===\n";
    cout << "    ";
    for (int c = 0; c < mt.soCot; ++c) {
        cout << setw(4) << (c + 1);
    }
    cout << "\n";

    for (int h = 0; h < mt.soHang; ++h) {
        cout << "  " << static_cast<char>('A' + h) << " ";
        bool coVip = false;

        for (int c = 0; c < mt.soCot; ++c) {
            size_t chiSo = static_cast<size_t>(h) * static_cast<size_t>(mt.soCot) + static_cast<size_t>(c);
            char kyHieu = 'T';
            if (mt.trangThai[chiSo] == GHE_KHONG_BAN)
                kyHieu = 'X';
            else if (mt.trangThai[chiSo] == GHE_DA_BAN)
                kyHieu = 'B';
            else if (dangChon[chiSo] != 0)
                kyHieu = '*';

            if (phong.danhSachGhe[chiSo].loaiGhe == GHE_VIP)
                coVip = true;

            cout << setw(4) << kyHieu;
        }

        if (coVip)
            cout << "   [VIP +20.000d]";
        cout << "\n";
    }

    cout << "------------------------------------------------------------\n";
    cout << "Chu thich: T = Trong | B = Da ban | X = Khong ban | * = Dang chon tam\n";
    cout << "Ghe trong: " << demGheTrong(mt)
        << " | Da ban: " << demGheDaBan(mt)
        << " | Dang chon tam: " << dsGheChonTam.size() << "\n";
}

static void inHoaDonThanhCong(const KetQuaDatVe& kq, const string& tenPhim, const SuatChieu& suat) {
    cout << "\n==================== HOA DON DIEN TU ====================\n";
    cout << "Ma don      : " << kq.donHang.maDon << "\n";
    cout << "Khach hang  : " << kq.donHang.maKhachHang
        << " (Giam theo hang: " << kq.donHang.phanTramGiam << "%)\n";
    cout << "Suat chieu  : " << suat.maSuat << " - " << tenPhim
        << " | Phong " << suat.maPhong << "\n";
    cout << "Gio chieu   : " << dinhDangNgay(suat.ngayChieu) << " "
        << suat.gioBatDau << "-" << suat.gioKetThuc << "\n";
    cout << "Thoi diem   : " << dinhDangNgay(kq.donHang.ngayMua) << " "
        << kq.donHang.gioMua << "\n";
    cout << "---------------------------------------------------------\n";
    cout << "Chi tiet ve:\n";

    for (size_t i = 0; i < kq.danhSachVe.size(); ++i) {
        const Ve& v = kq.danhSachVe[i];
        cout << "  - " << v.maVe << " | Ghe " << setw(3) << left << v.maGhe << right
            << " | Co ban: " << dinhDangTien(v.giaCoBan)
            << " | Phu thu: " << dinhDangTien(v.phuThu)
            << " | Thuc tra: " << dinhDangTien(v.giaThucTra) << " d"
            << " | +" << v.diemCong << " diem\n";
    }

    cout << "---------------------------------------------------------\n";
    cout << "Tong thanh toan : " << dinhDangTien(kq.donHang.tongTien) << " VND\n";
    cout << "Tong diem cong  : +" << kq.tongDiemCong << " diem\n";
    cout << "Trang thai suat : " << kq.soGheDaBanSau << " da ban | "
        << kq.soGheTrongSau << " con trong\n";
    cout << "=========================================================\n";
}

KetQuaDatVe chayMenuDatVe(
    const SuatChieu& suat,
    const string& tenPhim,
    const string& maKhachHang,
    int phanTramGiam,
    const ThoiDiem& thoiDiemHienTai,
    const KhoPhongChieu& khoPhong,
    KhoGheTheoSuat& khoGhe,
    KhoDonHang& khoDon,
    KhoVe& khoVe
) {
    KetQuaDatVe kqCuoi;
    string lyDoLoi;

    if (!kiemTraSuatDuDieuKienDatVe(suat, thoiDiemHienTai, lyDoLoi)) {
        cout << "\n[Tu choi] " << lyDoLoi << "\n";
        kqCuoi.lyDoLoi = lyDoLoi;
        return kqCuoi;
    }

    const PhongChieu* phong = timPhongTheoMa(khoPhong, suat.maPhong);
    if (phong == nullptr) {
        cout << "\n[Loi] Khong tim thay phong chieu: " << suat.maPhong << "\n";
        kqCuoi.lyDoLoi = "Khong tim thay phong chieu.";
        return kqCuoi;
    }

    MaTranGhe mtHienTai;
    if (!taoBanSaoMaTranGhe(khoGhe, khoPhong, suat, mtHienTai, lyDoLoi)) {
        cout << "\n[Loi] " << lyDoLoi << "\n";
        kqCuoi.lyDoLoi = lyDoLoi;
        return kqCuoi;
    }

    if (demGheTrong(mtHienTai) <= 0) {
        cout << "\n[Tu choi] Suat chieu da het ve.\n";
        kqCuoi.lyDoLoi = "Suat chieu da het ve.";
        return kqCuoi;
    }

    vector<string> dsGheChonTam;

    while (true) {
        cout << "\n================ CHON GHE & DAT VE (R2) ================\n";
        cout << "Suat: " << suat.maSuat << " | Phim: " << tenPhim
            << " | Phong: " << suat.maPhong << "\n";
        cout << "Lich: " << dinhDangNgay(suat.ngayChieu) << " "
            << suat.gioBatDau << "-" << suat.gioKetThuc
            << " | Gia co ban: " << dinhDangTien(suat.giaVe) << " VND\n";
        cout << "Khach: " << (maKhachHang.empty() ? "(Chua dang nhap)" : maKhachHang)
            << " | Giam hang hien tai: " << phanTramGiam << "%\n";

        veSoDoGhe(mtHienTai, *phong, dsGheChonTam);

        cout << "Ghe dang chon tam: ";
        if (dsGheChonTam.empty()) {
            cout << "(chua co)\n";
        }
        else {
            for (size_t i = 0; i < dsGheChonTam.size(); ++i) {
                if (i > 0)
                    cout << ", ";
                cout << dsGheChonTam[i];
            }
            cout << "\n";
        }

        cout << "\n1. Chon them ghe\n";
        cout << "2. Bo chon mot ghe\n";
        cout << "3. Xem tong tien tam tinh\n";
        cout << "4. Xac nhan thanh toan (gia lap)\n";
        cout << "0. Quay lai (xoa lua chon tam, khong tao don)\n";

        int luaChon = -1;
        if (!docSoNguyenTrongKhoang("Lua chon cua ban: ", 0, 4, luaChon)) {
            dsGheChonTam.clear();
            kqCuoi.lyDoLoi = "Ket thuc dau vao.";
            return kqCuoi;
        }

        if (luaChon == 0) {
            dsGheChonTam.clear();
            cout << "[Thong bao] Da xoa lua chon tam. Khong thay doi du lieu.\n";
            return kqCuoi;
        }

        if (luaChon == 1) {
            cout << "Nhap ma ghe (chu hoa, vi du A3): ";
            string nhap;
            if (!docDongAnToan(nhap)) {
                dsGheChonTam.clear();
                return kqCuoi;
            }

            int h = -1;
            int c = -1;
            if (!phanTichMaGhe(nhap, mtHienTai.soHang, mtHienTai.soCot, h, c)) {
                cout << "[Loi] Ma ghe khong hop le hoac nam ngoai so do phong.\n";
                continue;
            }

            TrangThaiGhe tt = GHE_TRONG;
            if (!layTrangThaiGhe(mtHienTai, h, c, tt)) {
                cout << "[Loi] Khong doc duoc trang thai ghe.\n";
                continue;
            }

            string maChuan = taoMaGhe(h, c);
            if (tt == GHE_KHONG_BAN) {
                cout << "[Loi] Ghe " << maChuan << " khong duoc phep ban.\n";
                continue;
            }
            if (tt == GHE_DA_BAN) {
                cout << "[Loi] Ghe " << maChuan << " da co nguoi mua.\n";
                continue;
            }

            bool daCo = find(dsGheChonTam.begin(), dsGheChonTam.end(), maChuan) != dsGheChonTam.end();
            if (daCo) {
                cout << "[Loi] Ghe " << maChuan << " da co trong danh sach chon tam.\n";
                continue;
            }

            dsGheChonTam.push_back(maChuan);
            cout << "[OK] Da them ghe " << maChuan << " vao danh sach tam.\n";
        }
        else if (luaChon == 2) {
            if (dsGheChonTam.empty()) {
                cout << "[Thong bao] Chua co ghe nao de bo chon.\n";
                continue;
            }

            cout << "Nhap ma ghe muon bo chon: ";
            string nhap;
            if (!docDongAnToan(nhap)) {
                dsGheChonTam.clear();
                return kqCuoi;
            }

            int h = -1;
            int c = -1;
            if (!phanTichMaGhe(nhap, mtHienTai.soHang, mtHienTai.soCot, h, c)) {
                cout << "[Loi] Ma ghe khong hop le.\n";
                continue;
            }

            string maChuan = taoMaGhe(h, c);
            vector<string>::iterator it = find(dsGheChonTam.begin(), dsGheChonTam.end(), maChuan);
            if (it == dsGheChonTam.end()) {
                cout << "[Loi] Ghe " << maChuan << " khong nam trong danh sach tam.\n";
                continue;
            }

            dsGheChonTam.erase(it);
            cout << "[OK] Da bo chon ghe " << maChuan << ".\n";
        }
        else if (luaChon == 3) {
            if (dsGheChonTam.empty()) {
                cout << "[Thong bao] Chua chon ghe nao.\n";
                continue;
            }

            long long tongTien = 0;
            int tongDiem = 0;
            if (!tinhTienTamTinh(suat, khoPhong, khoGhe, dsGheChonTam,
                phanTramGiam, tongTien, tongDiem, lyDoLoi)) {
                cout << "[Loi] " << lyDoLoi << "\n";
                continue;
            }

            cout << "\n[Tam tinh] So ghe: " << dsGheChonTam.size()
                << " | Uu dai hang: " << phanTramGiam << "%"
                << " | Tong tien: " << dinhDangTien(tongTien) << " VND"
                << " | Diem du kien: +" << tongDiem << " diem\n";
        }
        else if (luaChon == 4) {
            if (maKhachHang.empty()) {
                cout << "[Tu choi] Chua dang nhap, khong duoc xac nhan mua ve (RB-03).\n";
                continue;
            }
            if (dsGheChonTam.empty()) {
                cout << "[Loi] Vui long chon it nhat 1 ghe truoc khi thanh toan.\n";
                continue;
            }

            long long tongTien = 0;
            int tongDiem = 0;
            if (!tinhTienTamTinh(suat, khoPhong, khoGhe, dsGheChonTam,
                phanTramGiam, tongTien, tongDiem, lyDoLoi)) {
                cout << "[Loi] " << lyDoLoi << "\n";
                continue;
            }

            cout << "\n--- XAC NHAN THANH TOAN GIA LAP ---\n";
            cout << "Tong tien phai tra: " << dinhDangTien(tongTien) << " VND"
                << " (du kien +" << tongDiem << " diem)\n";
            cout << "1. Mo phong thanh toan THANH CONG\n";
            cout << "2. Mo phong thanh toan THAT BAI\n";
            cout << "0. Huy buoc thanh toan\n";

            int ketQuaTT = -1;
            if (!docSoNguyenTrongKhoang("Chon ket qua: ", 0, 2, ketQuaTT)) {
                dsGheChonTam.clear();
                return kqCuoi;
            }

            if (ketQuaTT == 0) {
                cout << "[Thong bao] Da huy xac nhan thanh toan.\n";
                continue;
            }

            YeuCauDatVe yeuCau;
            yeuCau.maKhachHang = maKhachHang;
            yeuCau.phanTramGiam = phanTramGiam;
            yeuCau.suat = suat;
            yeuCau.thoiDiemHienTai = thoiDiemHienTai;
            yeuCau.dsMaGhe = dsGheChonTam;
            yeuCau.thanhToanThanhCong = (ketQuaTT == 1);

            KetQuaDatVe kq = datMuaVe(yeuCau, khoPhong, khoGhe, khoDon, khoVe);
            if (kq.thanhCong) {
                dsGheChonTam.clear();
                inHoaDonThanhCong(kq, tenPhim, suat);
                return kq;
            }

            cout << "[That bai] " << kq.lyDoLoi
                << " Khong co don, ve hay ghe nao bi thay doi.\n";
        }
    }
}