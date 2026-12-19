#include "persistence/DuLieuMau.h"
#include "persistence/DocBang.h"
using namespace std;

bool napDuLieuMau(DuLieu &dl, string &loi) {
    static DuLieu tam;
    if (!docBoCSV(tam, "data", nullptr, loi)) return false;
    tam.soDonMau = tam.soDon;
    dl = tam;
    return true;
}
