#include "dsa_core/structures/BangBam.h"
#include <string>

using namespace std;

// Ham bam: xac dinh vi tri ngan
int BangBam::ngan(const string &ma) const
{
    if (dau.empty())
        return -1;

    unsigned long long giaTri = 0;

    for (int i = 0; i < (int)ma.length(); i++)
    {
        giaTri = giaTri * 31 + (unsigned char)ma[i];
        giaTri = giaTri % dau.size();
    }

    return (int)giaTri;
}

// Tim kiem suat chieu theo ma
int BangBam::tim(const SuatChieu ds[], const string &ma) const
{
    if (ma.empty())
        return -1;

    int b = ngan(ma);

    if (b == -1)
        return -1;

    int i = dau[b];

    while (i != -1)
    {
        if (ds[i].maSuat == ma)
        {
            return i;
        }

        i = ke[i];
    }

    return -1;
}

// Xay dung bang bam
bool BangBam::dung(const SuatChieu ds[], int n,
                   string &loi, int soNgan)
{
    loi.clear();

    // Kiem tra du lieu dau vao
    if (n < 0 || soNgan < 0)
    {
        loi = "Kich thuoc bang bam khong hop le";
        return false;
    }

    // Xac dinh so ngan
    if (soNgan == 0)
    {
        soNgan = n + n / 2 + 1;
    }

    // Khoi tao bang bam tam
    BangBam tam;

    tam.dau.resize(soNgan, -1);
    tam.ke.resize(n, -1);
    tam.chuoiDaiNhat = 0;

    // Duyet danh sach suat chieu
    for (int i = 0; i < n; i++)
    {
        string ma = ds[i].maSuat;

        // Kiem tra ma rong
        if (ma.empty())
        {
            loi = "Ma suat rong o dong " + to_string(i + 1);
            return false;
        }

        // Tim vi tri ngan
        int b = tam.ngan(ma);

        int j = tam.dau[b];
        int doDai = 1;

        // Kiem tra trung ma
        while (j != -1)
        {
            if (ds[j].maSuat == ma)
            {
                loi = "Trung ma suat " + ma;
                return false;
            }

            doDai++;
            j = tam.ke[j];
        }

        // Them phan tu vao dau danh sach lien ket
        tam.ke[i] = tam.dau[b];
        tam.dau[b] = i;

        // Cap nhat chuoi dai nhat
        if (doDai > tam.chuoiDaiNhat)
        {
            tam.chuoiDaiNhat = doDai;
        }
    }

    // Cap nhat bang bam chinh
    dau.swap(tam.dau);
    ke.swap(tam.ke);
    chuoiDaiNhat = tam.chuoiDaiNhat;

    return true;
}

// Tinh he so tai cua bang bam
double BangBam::heSoTai() const
{
    if (dau.empty())
    {
        return 0;
    }

    return (double)ke.size() / dau.size();
}
