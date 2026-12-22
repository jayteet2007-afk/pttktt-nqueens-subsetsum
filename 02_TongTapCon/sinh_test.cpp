// Sinh bo test cho bai toan tong tap con (quay lui cat nhanh va meet-in-the-middle).
//   g++ -O2 -std=c++17 -o sinh_test sinh_test.cpp
//   ./sinh_test [thu_muc]        ->  tao thu muc (mac dinh tests_qlm/) gom cac tep test + danh_sach.txt
// Bo sinh so ngau nhien la LCG 64 bit tu viet nen cho ra CUNG du lieu tren moi may va moi trinh bien dich.
// Moi tep test: dong 1 "n S", dong 2 n so a_1 ... a_n.
// danh_sach.txt moi dong: tep serie loai muc so_lan chay_quay_lui chay_mitm
#include <bits/stdc++.h>
#ifdef _WIN32
#include <direct.h>
#define TAO_THU_MUC(d) _mkdir(d)
#else
#include <sys/stat.h>
#define TAO_THU_MUC(d) mkdir(d, 0755)
#endif
using namespace std;
typedef unsigned long long ull;
typedef long long ll;

struct LCG {
    ull x;
    explicit LCG(ull seed) { x = seed * 0x9E3779B97F4A7C15ULL + 1; }
    ull next() { x = x * 6364136223846793005ULL + 1442695040888963407ULL; return x >> 33; }   // 31 bit
    ll rand(ll lo, ll hi) { return lo + (ll)(next() % (ull)(hi - lo + 1)); }                  // [lo, hi]
};

const ll V = 10000;                                            // a_i ngau nhien trong [1, V]
const vector<int> SERIE_A_N = {10, 14, 18, 22, 26, 30, 34, 38, 40};
const int QL_MAX = 38;                                         // quay lui chi chay den n nay
const ll V_C = 1000000000LL;                                   // Serie C: a_i den 1e9
const int SERIE_B_N = 30;
const vector<pair<string, double>> SERIE_B_F = {{"0.02", 0.02}, {"0.05", 0.05}, {"0.1", 0.1}, {"0.2", 0.2},
                                                {"0.3", 0.3},  {"0.4", 0.4},  {"0.5", 0.5}, {"0.75", 0.75}};
const int SO_DE = 5;                                           // so de ngau nhien (seed 1..5) moi muc
const int SO_LAN_W = 5;                                        // loai W: 1 de, do 5 lan

vector<ll> mangNgauNhien(int n, int seed, ll v) {
    LCG g((ull)seed * 1000 + n);
    vector<ll> a(n);
    for (auto& x : a) x = g.rand(1, v);
    return a;
}

void ghi(const string& thuMuc, const string& ten, const vector<ll>& a, ll S) {
    ofstream f(thuMuc + "/" + ten);
    f << a.size() << " " << S << "\n";
    for (size_t i = 0; i < a.size(); i++) f << (i ? " " : "") << a[i];
    f << "\n";
}

int main(int argc, char** argv) {
    string thuMuc = argc > 1 ? argv[1] : "tests_qlm";
    TAO_THU_MUC(thuMuc.c_str());
    vector<string> dong;
    // Serie A: tang n
    for (int n : SERIE_A_N) {
        for (int seed = 1; seed <= SO_DE; seed++) {
            auto a = mangNgauNhien(n, seed, V);
            ll tong = accumulate(a.begin(), a.end(), 0LL), S = tong / 2;
            string ten = "A_R_n" + to_string(n) + "_s" + to_string(seed) + ".txt";
            ghi(thuMuc, ten, a, S);
            dong.push_back(ten + " A R " + to_string(n) + " 1 " + to_string(n <= QL_MAX) + " 1");
        }
        // du lieu xau: a = 2,4,...,2n va S le -> khong co nghiem, cat nhanh hau nhu khong tac dung
        vector<ll> a(n);
        for (int i = 0; i < n; i++) a[i] = 2 * (i + 1);
        ll S = ((ll)n * (n + 1) / 2) | 1;
        string ten = "A_W_n" + to_string(n) + ".txt";
        ghi(thuMuc, ten, a, S);
        dong.push_back(ten + " A W " + to_string(n) + " " + to_string(SO_LAN_W) + " " + to_string(n <= QL_MAX) + " 1");
    }
    // Serie B: n co dinh, tang S
    for (auto& [tenF, f] : SERIE_B_F) {
        for (int seed = 1; seed <= SO_DE; seed++) {
            auto a = mangNgauNhien(SERIE_B_N, seed, V);
            ll tong = accumulate(a.begin(), a.end(), 0LL);
            ll S = max(1LL, (ll)nearbyint(f * (double)tong));      // lam tron ve so chan khi .5 (nhu round cua Python)
            string ten = "B_R_f" + tenF + "_s" + to_string(seed) + ".txt";
            ghi(thuMuc, ten, a, S);
            dong.push_back(ten + " B R " + tenF + " 1 1 1");
        }
    }
    // Serie C: so lon (a_i trong [1, 1e9], S = nua tong), kieu du lieu cua bai CSES Meet in the Middle
    for (int n : SERIE_A_N) {
        for (int seed = 1; seed <= SO_DE; seed++) {
            auto a = mangNgauNhien(n, seed, V_C);
            ll S = accumulate(a.begin(), a.end(), 0LL) / 2;
            string ten = "C_R_n" + to_string(n) + "_s" + to_string(seed) + ".txt";
            ghi(thuMuc, ten, a, S);
            dong.push_back(ten + " C R " + to_string(n) + " 1 " + to_string(n <= QL_MAX) + " 1");
        }
    }
    ofstream ds(thuMuc + "/danh_sach.txt");
    for (auto& d : dong) ds << d << "\n";
    cout << "Da tao " << dong.size() << " test trong " << thuMuc << "/\n";
}
