// ============================================================================
//  BAI TOAN TONG TAP CON (DEM SO TAP CON CO TONG = S)
//  Hai giai thuat: (1) quay lui cat nhanh   (2) meet-in-the-middle
//
//  Dau vao : n so nguyen DUONG a[0..n-1], so nguyen S >= 1
//  Dau ra  : so tap con (tinh theo vi tri) co tong dung bang S
//
//  Bien dich : g++ -O2 -std=c++17 -o quay_lui_mitm quay_lui_mitm.cpp
//  Chay      : ./quay_lui_mitm test                      (kiem thu tinh dung)
//              ./quay_lui_mitm demo                      (vi du chay tay)
//              ./quay_lui_mitm bench tests/danh_sach.txt ketqua_qlm.csv
// ============================================================================
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
// ---------------------------------------------------------------------------
// 1. QUAY LUI CAT NHANH
//    Cay trang thai: nut (i, hien) = da xet i so dau, tong cac so da lay = hien.
//    suf[i] = a[i] + ... + a[n-1] (tong cac so CHUA xet).
//    Moi nut kiem tra theo thu tu:
//      (1) hien == S            -> dem 1 tap, DUNG (lay them so duong se vuot S)
//      (2) hien >  S            -> cat (tong chi tang them)
//      (3) hien + suf[i] < S    -> cat (lay het so con lai cung khong du)
//    roi moi ra hai nhanh: lay a[i] / khong lay a[i].
//    Sap xep GIAM DAN truoc de cac so lon duoc quyet dinh som -> cat som hon.
// ---------------------------------------------------------------------------
template <bool C>
struct QuayLui {
    const vector<ll>& a;
    const vector<ll>& suf;
    ll S;
    ll nut = 0;       // so nut (so loi goi de quy)     - chi dem khi C = true
    ll soSanh = 0;    // so phep so sanh da thuc hien   - chi dem khi C = true
    QuayLui(const vector<ll>& a_, const vector<ll>& suf_, ll S_) : a(a_), suf(suf_), S(S_) {}

    ll dem(int i, ll hien) {
        if (C) nut++;
        if (C) soSanh++;
        if (hien == S) return 1;
        if (C) soSanh++;
        if (hien > S) return 0;
        if (C) soSanh++;
        if (hien + suf[i] < S) return 0;   // khi i = n thi suf[n] = 0 va hien < S nen luon dung o day
        return dem(i + 1, hien + a[i]) + dem(i + 1, hien);
    }
};

// Tra ve so tap con. Neu C = true thi ghi them nut va soSanh.
template <bool C>
ll giaiQuayLui(vector<ll> a, ll S, ll* nut = nullptr, ll* soSanh = nullptr) {
    sort(a.rbegin(), a.rend());                       // giam dan
    int n = a.size();
    vector<ll> suf(n + 1, 0);
    for (int i = n - 1; i >= 0; i--) suf[i] = suf[i + 1] + a[i];
    QuayLui<C> q(a, suf, S);
    ll kq = q.dem(0, 0);
    if (C) { *nut = q.nut; *soSanh = q.soSanh; }
    return kq;
}

// ---------------------------------------------------------------------------
// 2. MEET-IN-THE-MIDDLE
//    Chia mang thanh nua dau (h = n/2 so) va nua sau. Moi nua: liet ke tong cua
//    moi tap con, GIU SAN THU TU TANG bang cach tron hai danh sach da sap xep:
//         L moi = tron( L,  L + a[i] )        (bo cac tong > S)
//    nen khong can sort va tong chi phi la O(2^(n/2)).
//    Sau do dem cac cap (x thuoc A, y thuoc B) co x + y = S bang hai con tro
//    (A tang dan tu dau, B giam dan tu cuoi), xu ly gia tri trung nhau bang
//    ca * cb.
// ---------------------------------------------------------------------------
template <bool C>
static void sinhTong(const vector<ll>& a, int l, int r, ll S, vector<ll>& L, ll& ghi) {
    L.assign(1, 0);                                   // tap rong co tong 0
    vector<ll> M;
    for (int i = l; i < r; i++) {
        M.clear();
        size_t m = L.size(), p = 0, q = 0;
        const ll ai = a[i];
        while (p < m || q < m) {
            ll vq = LLONG_MAX;
            if (q < m) {
                vq = L[q] + ai;
                if (vq > S) { q = m; vq = LLONG_MAX; }   // L tang dan nen cac so sau cung vuot S
            }
            if (p >= m && q >= m) break;
            if (p < m && (q >= m || L[p] <= vq)) M.push_back(L[p++]);   // khong lay a[i]
            else { M.push_back(vq); q++; }                              // lay a[i]
            if (C) ghi++;
        }
        L.swap(M);
    }
}

template <bool C>
ll giaiMITM(const vector<ll>& a, ll S, ll* ops = nullptr, ll* kichA = nullptr, ll* kichB = nullptr) {
    int n = a.size(), h = n / 2;
    vector<ll> A, B;
    ll ghi = 0;
    sinhTong<C>(a, 0, h, S, A, ghi);
    sinhTong<C>(a, h, n, S, B, ghi);
    ll buoc = 0, dem = 0;
    ll i = 0, j = (ll)B.size() - 1;
    while (i < (ll)A.size() && j >= 0) {
        ll s = A[i] + B[j];
        if (s < S) { i++; if (C) buoc++; }          // moi buoc di chuyen 1 con tro = 1 phep
        else if (s > S) { j--; if (C) buoc++; }
        else {
            ll x = A[i], y = B[j], ca = 0, cb = 0;
            while (i < (ll)A.size() && A[i] == x) { ca++; i++; if (C) buoc++; }
            while (j >= 0 && B[j] == y) { cb++; j--; if (C) buoc++; }
            dem += ca * cb;
        }
    }
    if (C) { *ops = ghi + buoc; *kichA = A.size(); *kichB = B.size(); }
    return dem;
}

// ---------------------------------------------------------------------------
// Cac cach KIEM TRA DOC LAP (chi dung de kiem thu, khong phai giai thuat chinh)
// ---------------------------------------------------------------------------
ll vetCanBitmask(const vector<ll>& a, ll S) {          // n <= 22
    int n = a.size();
    ll dem = 0;
    for (ll mask = 0; mask < (1LL << n); mask++) {
        ll t = 0;
        for (int i = 0; i < n; i++) if (mask >> i & 1) t += a[i];
        dem += (t == S);
    }
    return dem;
}
ll quyHoachDongDem(const vector<ll>& a, ll S) {         // S <= vai chuc trieu
    vector<ll> dp(S + 1, 0);
    dp[0] = 1;
    for (ll x : a) for (ll s = S; s >= x; s--) dp[s] += dp[s - x];
    return dp[S];
}

// QHD cho bang so sanh chung: tra dap an; ops = so phep cap nhat dp[s] += dp[s - x] = sum(S - a_i + 1) (a_i <= S)
template <bool C>
ull giaiQHD(const vector<ll>& a, ll S, ll* ops = nullptr) {
    vector<ull> dp(S + 1, 0);
    dp[0] = 1;
    ll dem = 0;
    for (ll x : a) {
        if (x > S) continue;
        for (ll s = S; s >= x; s--) {
            dp[s] += dp[s - x];
            if constexpr (C) dem++;
        }
    }
    if (C) *ops = dem;
    return dp[S];
}
static const ll S_TOI_DA_QHD = 60000000LL;   // gioi han bo nho (~480 MB)

// ---------------------------------------------------------------------------
// Doc test:  dong 1: "n S";  dong 2: n so
// ---------------------------------------------------------------------------
bool docTest(const string& path, vector<ll>& a, ll& S) {
    ifstream f(path);
    if (!f) return false;
    int n;
    f >> n >> S;
    a.resize(n);
    for (ll& x : a) f >> x;
    return (bool)f;
}

// ---------------------------------------------------------------------------
// Do thoi gian: lap lai den khi du ~3 ms roi chia, de thoi gian nho khong bi nhieu
// ---------------------------------------------------------------------------
template <class F>
double doMs(F f) {
    using clk = chrono::steady_clock;
    int lap = 1;
    for (;;) {
        auto t0 = clk::now();
        for (int k = 0; k < lap; k++) f();
        double ms = chrono::duration<double, milli>(clk::now() - t0).count();
        if (ms >= 3.0 || lap >= (1 << 20)) return ms / lap;
        lap *= 2;
    }
}

// ---------------------------------------------------------------------------
int kiemThu() {
    int loi = 0, tong = 0;
    auto kt = [&](bool ok, const string& ten) { tong++; if (!ok) { loi++; cout << "SAI: " << ten << "\n"; } };

    // (1) test nho co dap an biet truoc
    struct Ca { vector<ll> a; ll S; ll kq; };
    vector<Ca> ca = {
        {{2, 3, 5, 7, 8}, 10, 3},            // {2,3,5} {2,8} {3,7}
        {{1, 1, 1, 1}, 2, 6},                // C(4,2)
        {{5}, 5, 1}, {{5}, 4, 0},
        {{1, 2, 3, 2}, 5, 3},                // vi du cua CSES 1628 (x = 5)
        {{3, 34, 4, 12, 5, 2}, 9, 2},        // {4,5} {3,4,2}
        {{4, 4, 4}, 8, 3},
        {{10, 20}, 5, 0},
    };
    for (size_t k = 0; k < ca.size(); k++) {
        kt(giaiQuayLui<false>(ca[k].a, ca[k].S) == ca[k].kq, "QL ca " + to_string(k));
        kt(giaiMITM<false>(ca[k].a, ca[k].S) == ca[k].kq, "MITM ca " + to_string(k));
    }
    // (2) ngau nhien, n <= 20: so voi vet can bitmask
    mt19937_64 rng(2026);
    for (int it = 0; it < 3000; it++) {
        int n = 1 + rng() % 18;
        ll mx = 1 + rng() % 40;
        vector<ll> a(n);
        for (ll& x : a) x = 1 + rng() % mx;
        ll tong_ = accumulate(a.begin(), a.end(), 0LL);
        ll S = 1 + rng() % (tong_ + 2);
        ll v = vetCanBitmask(a, S);
        kt(giaiQuayLui<false>(a, S) == v, "QL vs vet can");
        kt(giaiMITM<false>(a, S) == v, "MITM vs vet can");
        ll nut, ss, ops, kA, kB;
        kt(giaiQuayLui<true>(a, S, &nut, &ss) == v, "QL (co dem) vs vet can");
        kt(giaiMITM<true>(a, S, &ops, &kA, &kB) == v, "MITM (co dem) vs vet can");
        kt(nut <= (1LL << (n + 1)) - 1, "so nut <= 2^(n+1)-1");
    }
    // (3) ngau nhien, n <= 30, so voi quy hoach dong (S nho)
    for (int it = 0; it < 400; it++) {
        int n = 20 + rng() % 11;
        ll mx = 1 + rng() % 200;
        vector<ll> a(n);
        for (ll& x : a) x = 1 + rng() % mx;
        ll S = 1 + rng() % (accumulate(a.begin(), a.end(), 0LL) / 2 + 1);
        ll d = quyHoachDongDem(a, S);
        kt(giaiMITM<false>(a, S) == d, "MITM vs QHD");
        kt(giaiQuayLui<false>(a, S) == d, "QL vs QHD");
    }
    // (4) n = 40: MITM so voi QHD (S nho)
    for (int it = 0; it < 20; it++) {
        int n = 40;
        vector<ll> a(n);
        for (ll& x : a) x = 1 + rng() % 300;
        ll S = 1 + rng() % 4000;
        kt(giaiMITM<false>(a, S) == quyHoachDongDem(a, S), "MITM n=40 vs QHD");
    }
    // (5) so nut khong cat nhanh = 2^(n+1)-1: dat S ngoai pham vi nhung tat ca cat deu khong kich hoat?
    //     (khong the) -> thay bang: so nut luon >= 2n+1 neu co nghiem khong, bo qua.
    cout << "Kiem thu: " << tong << " phep so sanh, so loi = " << loi << "\n";
    return loi;
}

void demo() {
    vector<ll> a = {2, 3, 5, 7, 8};
    ll S = 10, nut, ss, ops, kA, kB;
    ll kq = giaiQuayLui<true>(a, S, &nut, &ss);
    printf("a = (2,3,5,7,8), S = 10\n");
    printf("Quay lui: dap an %lld, so nut %lld (day du: %lld), so phep so sanh %lld\n", kq, nut, (1LL << (a.size() + 1)) - 1, ss);
    ll k2 = giaiMITM<true>(a, S, &ops, &kA, &kB);
    printf("MITM    : dap an %lld, |A| = %lld, |B| = %lld, so phep %lld\n", k2, kA, kB, ops);
}

int bench(const string& manifest, const string& outPath) {
    ifstream mf(manifest);
    if (!mf) { cerr << "Khong mo duoc " << manifest << "\n"; return 1; }
    ofstream out(outPath);
    out << "serie,loai,muc,tep,n,S,tong,lan,thuat_toan,dap_an,nut,so_sanh,ops,list_a,list_b,ms,dung\n";
    string tep, serie, loai, muc;
    int soLan, chayQL, chayMITM;
    string thuMuc = manifest.substr(0, manifest.find_last_of("/\\") + 1);
    while (mf >> tep >> serie >> loai >> muc >> soLan >> chayQL >> chayMITM) {
        vector<ll> a; ll S;
        if (!docTest(thuMuc + tep, a, S)) { cerr << "Khong doc duoc " << tep << "\n"; return 1; }
        ll tong = accumulate(a.begin(), a.end(), 0LL);
        int n = a.size();
        ll nut = 0, ss = 0, ops = 0, kA = 0, kB = 0;
        ll kqQL = -1, kqM = -1;
        if (chayQL) kqQL = giaiQuayLui<true>(a, S, &nut, &ss);          // phien DEM
        if (chayMITM) kqM = giaiMITM<true>(a, S, &ops, &kA, &kB);
        if (chayQL && chayMITM && kqQL != kqM) { cerr << "KHAC NHAU o " << tep << "\n"; return 2; }
        // kiem tra doc lap neu re
        ll dapAn = chayMITM ? kqM : kqQL;
        // QHD: chay cho Serie A (loai R) va Serie B khi S du nho (bo A_W vi do la xau nhat cua QL)
        bool chayQHD = ((serie == "A" && loai == "R") || serie == "B") && S <= S_TOI_DA_QHD;
        ll opsQHD = 0, kqQHD = -1;
        if (chayQHD) {
            kqQHD = giaiQHD<true>(a, S, &opsQHD);
            if (kqQHD != dapAn) { cerr << "QHD KHAC o " << tep << "\n"; return 2; }
            volatile ll warm = giaiQHD<false>(a, S); (void)warm;   // khoi dong 1 lan truoc khi bam gio
        }
        // kiem tra doc lap (khong goi lai quyHoachDongDem neu chayQHD da kiem tra roi)
        bool dung = true;
        if ((int)a.size() <= 20) dung = dung && (vetCanBitmask(a, S) == dapAn);
        else if (!chayQHD && S <= 3000000) dung = dung && (quyHoachDongDem(a, S) == dapAn);
        for (int lan = 1; lan <= soLan; lan++) {
            if (chayQHD) {
                volatile ll sink = 0;
                double ms = doMs([&] { sink = giaiQHD<false>(a, S); });
                out << serie << "," << loai << "," << muc << "," << tep << "," << n << "," << S << "," << tong << ","
                    << lan << ",qhd," << kqQHD << ",,," << opsQHD << ",,," << fixed << setprecision(6) << ms << "," << dung << "\n";
            }
            if (chayQL) {
                volatile ll sink = 0;
                double ms = doMs([&] { sink = giaiQuayLui<false>(a, S); });   // phien BAM GIO (khong dem)
                out << serie << "," << loai << "," << muc << "," << tep << "," << n << "," << S << "," << tong << ","
                    << lan << ",quay_lui," << kqQL << "," << nut << "," << ss << ",,,," << fixed << setprecision(6) << ms << "," << dung << "\n";
            }
            if (chayMITM) {
                volatile ll sink = 0;
                double ms = doMs([&] { sink = giaiMITM<false>(a, S); });
                out << serie << "," << loai << "," << muc << "," << tep << "," << n << "," << S << "," << tong << ","
                    << lan << ",mitm," << kqM << ",,," << ops << "," << kA << "," << kB << "," << fixed << setprecision(6) << ms << "," << dung << "\n";
            }
        }
        cerr << "xong " << tep << "\n";
    }
    return 0;
}

// Che do "chay": doc cac file test (khong nhap tay), chay ca hai thuat toan, in bang ket qua.
// Neu file dau vao la danh_sach.txt thi chay tat ca tep trong do (cung thu muc); neu la mot file test thi chay file do.
static int chay(int argc, char** argv) {
    vector<string> dsTep;
    for (int i = 2; i < argc; i++) {
        string p = argv[i];
        if (p.size() >= 13 && p.substr(p.size() - 13) == "danh_sach.txt") {
            string thuMuc = p.substr(0, p.size() - 13);
            ifstream f(p);
            string tep;
            while (f >> tep) {
                dsTep.push_back(thuMuc + tep);
                string rest; getline(f, rest);
            }
        } else dsTep.push_back(p);
    }
    cout << "tep | n | S | dap_an_QL | nut_QL | ms_QL | dap_an_MITM | ops_MITM | ms_MITM | khop\n";
    int sai = 0;
    for (auto& p : dsTep) {
        vector<ll> a; ll S;
        if (!docTest(p, a, S)) { cerr << "Khong doc duoc " << p << "\n"; return 1; }
        ll nut = 0, ss = 0, ops = 0, kA = 0, kB = 0;
        bool coQL = a.size() <= 38;   // n lon hon 38: quay lui qua lau, bo qua
        ll kq1 = -1;
        double ms1 = -1;
        if (coQL) {
            kq1 = giaiQuayLui<true>(a, S, &nut, &ss);
            volatile ll sink = 0;
            ms1 = doMs([&] { sink = giaiQuayLui<false>(a, S); });
        }
        ll kq2 = giaiMITM<true>(a, S, &ops, &kA, &kB);
        volatile ll sink2 = 0;
        double ms2 = doMs([&] { sink2 = giaiMITM<false>(a, S); });
        bool khop = !coQL || kq1 == kq2;
        if (!khop) sai++;
        string ten = p.substr(p.find_last_of("/\\") == string::npos ? 0 : p.find_last_of("/\\") + 1);
        cout << ten << " | " << a.size() << " | " << S << " | ";
        if (coQL) cout << kq1 << " | " << nut << " | " << fixed << setprecision(3) << ms1 << " | ";
        else cout << "bo qua | - | - | ";
        cout << kq2 << " | " << ops << " | " << fixed << setprecision(3) << ms2 << " | " << (khop ? "OK" : "SAI") << "\n";
    }
    cout << (sai ? "CO TEST SAI\n" : "Tat ca khop\n");
    return sai ? 1 : 0;
}

int main(int argc, char** argv) {
    string cmd = argc > 1 ? argv[1] : "test";
    if (cmd == "chay" && argc >= 3) return chay(argc, argv);
    if (cmd == "test") return kiemThu() ? 1 : 0;
    if (cmd == "demo") { demo(); return 0; }
    if (cmd == "bench" && argc >= 4) return bench(argv[2], argv[3]);
    cerr << "Dung: " << argv[0] << " test | demo | chay <tep.txt|danh_sach.txt> | bench <danh_sach.txt> <ketqua.csv>\n";
    return 1;
}
