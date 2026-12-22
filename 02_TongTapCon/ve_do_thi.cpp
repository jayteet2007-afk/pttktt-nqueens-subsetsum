// Tong hop so lieu va ve do thi (SVG) cho bai tong tap con, hoan toan bang C++ (khong can thu vien ngoai).
//   g++ -O2 -std=c++17 -o ve_do_thi ve_do_thi.cpp
//   ./ve_do_thi ketqua_qlm.csv   ->  hinh_A.svg, hinh_B.svg, hinh_C.svg, tong_hop_qlm.csv, he_so_khop.txt
// Doc file so lieu tho ketqua_qlm.csv do "./qlm bench" ghi ra. Truc y theo thang log.
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

struct Dong {
    string serie, loai, muc, tep, tt;
    ll n = 0, S = 0, tong = 0, lan = 0, dapAn = 0;
    bool coNut = false, coSS = false, coOps = false, coLA = false, coLB = false;
    double nut = 0, ss = 0, ops = 0, la = 0, lb = 0, ms = 0;
    bool dung = false;
};
struct Nhom {
    string serie, loai, muc, tt;
    ll n = 0;
    int soDe = 0, soLan = 0;
    double dapAn = 0, msTb = 0, msSd = 0;
    double nutTb = 0, nutSd = 0, ssTb = 0, opsTb = 0, opsSd = 0, laTb = 0, lbTb = 0;
    bool coNut = false, coSS = false, coOps = false, coLA = false, coLB = false;
};

vector<string> tach(const string& s) {
    vector<string> r; string cur;
    for (char c : s) { if (c == ',') { r.push_back(cur); cur.clear(); } else if (c != '\r') cur += c; }
    r.push_back(cur);
    return r;
}
double tb(const vector<double>& v) { double s = 0; for (double x : v) s += x; return v.empty() ? 0 : s / v.size(); }
double sd(const vector<double>& v) {   // do lech chuan mau (n-1)
    if (v.size() < 2) return 0;
    double m = tb(v), s = 0; for (double x : v) s += (x - m) * (x - m);
    return sqrt(s / (v.size() - 1));
}
double canOps(ll n) { ll h = n / 2; return 3.0 * (pow(2.0, h) + pow(2.0, n - h)) - 4; }

vector<Dong> doc(const string& path) {
    ifstream f(path);
    if (!f) { cerr << "Khong mo duoc " << path << "\n"; exit(1); }
    string dong; getline(f, dong);   // tieu de
    vector<Dong> rows;
    while (getline(f, dong)) {
        if (dong.empty()) continue;
        auto c = tach(dong);
        if (c.size() < 17) continue;
        Dong r;
        r.serie = c[0]; r.loai = c[1]; r.muc = c[2]; r.tep = c[3];
        r.n = stoll(c[4]); r.S = stoll(c[5]); r.tong = stoll(c[6]); r.lan = stoll(c[7]);
        r.tt = c[8]; r.dapAn = stoll(c[9]);
        if (!c[10].empty()) { r.coNut = true; r.nut = stod(c[10]); }
        if (!c[11].empty()) { r.coSS = true; r.ss = stod(c[11]); }
        if (!c[12].empty()) { r.coOps = true; r.ops = stod(c[12]); }
        if (!c[13].empty()) { r.coLA = true; r.la = stod(c[13]); }
        if (!c[14].empty()) { r.coLB = true; r.lb = stod(c[14]); }
        r.ms = stod(c[15]); r.dung = c[16] == "1";
        rows.push_back(r);
    }
    return rows;
}

vector<Nhom> tongHop(const vector<Dong>& rows) {
    // gom theo (serie, loai, muc, thuat_toan). Moi tep la mot de; thoi gian: tb tat ca cac lan do;
    // cac so dem: tb theo de (lay lan do dau cua moi de).
    map<tuple<string, string, string, string>, vector<const Dong*>> g;
    for (auto& r : rows) g[{r.serie, r.loai, r.muc, r.tt}].push_back(&r);
    vector<Nhom> out;
    for (auto& [k, rs] : g) {
        Nhom o;
        tie(o.serie, o.loai, o.muc, o.tt) = k;
        o.n = rs[0]->n;
        map<string, const Dong*> de;
        for (auto* r : rs) if (!de.count(r->tep)) de[r->tep] = r;
        o.soDe = de.size(); o.soLan = rs.size();
        vector<double> ms, da, nut, ss, ops, la, lb;
        for (auto* r : rs) ms.push_back(r->ms);
        for (auto& [t, r] : de) {
            da.push_back((double)r->dapAn);
            if (r->coNut) nut.push_back(r->nut);
            if (r->coSS) ss.push_back(r->ss);
            if (r->coOps) ops.push_back(r->ops);
            if (r->coLA) la.push_back(r->la);
            if (r->coLB) lb.push_back(r->lb);
        }
        o.dapAn = tb(da); o.msTb = tb(ms); o.msSd = sd(ms);
        o.coNut = !nut.empty(); o.nutTb = tb(nut); o.nutSd = sd(nut);
        o.coSS = !ss.empty(); o.ssTb = tb(ss);
        o.coOps = !ops.empty(); o.opsTb = tb(ops); o.opsSd = sd(ops);
        o.coLA = !la.empty(); o.laTb = tb(la);
        o.coLB = !lb.empty(); o.lbTb = tb(lb);
        out.push_back(o);
    }
    return out;
}

vector<Nhom> chon(const vector<Nhom>& out, const string& serie, const string& loai, const string& tt) {
    vector<Nhom> r;
    for (auto& o : out) if (o.serie == serie && o.loai == loai && o.tt == tt) r.push_back(o);
    sort(r.begin(), r.end(), [&](const Nhom& a, const Nhom& b) {
        return serie == "A" || serie == "C" ? a.n < b.n : stod(a.muc) < stod(b.muc);
    });
    return r;
}

// hoi quy tuyen tinh ln y = a + b x  ->  y = c * co_so^x ; tra ve {c, co_so, R2}
array<double, 3> hoiQuyLog(const vector<double>& x, const vector<double>& y) {
    int m = x.size(); double sx = 0, sy = 0, sxx = 0, sxy = 0;
    vector<double> ly(m);
    for (int i = 0; i < m; i++) { ly[i] = log(y[i]); sx += x[i]; sy += ly[i]; sxx += x[i] * x[i]; sxy += x[i] * ly[i]; }
    double b = (m * sxy - sx * sy) / (m * sxx - sx * sx), a = (sy - b * sx) / m;
    double ssRes = 0, ssTot = 0, my = sy / m;
    for (int i = 0; i < m; i++) { double p = a + b * x[i]; ssRes += (ly[i] - p) * (ly[i] - p); ssTot += (ly[i] - my) * (ly[i] - my); }
    return {exp(a), exp(b), ssTot > 0 ? 1 - ssRes / ssTot : 1.0};
}

// ------------------------------------------------------------------ ve SVG
struct Duong {
    string nhan, mau;
    int kieu = 0;                // 0: duong lien + diem, 1: net dut, 2: net cham
    bool rong = false;           // diem rong (hinh vuong trang) cho du lieu "xau nhat"
    vector<pair<double, double>> pt;
};
string esc(const string& s) {
    string r; for (char c : s) { if (c == '<') r += "&lt;"; else if (c == '&') r += "&amp;"; else r += c; }
    return r;
}
string so(double v) { char b[32]; snprintf(b, sizeof b, "%.1f", v); return b; }

// ve mot khung do thi vao svg tai (ox, oy); truc y log; tra ve chieu cao da dung
int veKhung(ostream& o, double ox, double oy, const string& tieuDe, const string& nx, const string& ny,
            vector<Duong> ds, double xmin, double xmax, double ymin = 0, double ymax = 0) {
    const double W = 520, H = 300, L = 62, R = 14, T = 30, B = 40;
    if (ymin <= 0) {   // tu chon khoang decade theo du lieu
        double lo = 1e300, hi = -1e300;
        for (auto& d : ds) for (auto& p : d.pt) if (p.second > 0) { lo = min(lo, p.second); hi = max(hi, p.second); }
        ymin = pow(10, floor(log10(lo))); ymax = pow(10, ceil(log10(hi)));
        if (ymax <= ymin) ymax = ymin * 10;
    }
    double lmin = log10(ymin), lmax = log10(ymax);
    auto X = [&](double x) { return ox + L + (x - xmin) / (xmax - xmin) * (W - L - R); };
    auto Y = [&](double y) { return oy + T + (1 - (log10(max(y, ymin)) - lmin) / (lmax - lmin)) * (H - T - B); };
    o << "<text x='" << so(ox + W / 2) << "' y='" << so(oy + 18) << "' text-anchor='middle' font-size='13' font-weight='bold'>" << esc(tieuDe) << "</text>\n";
    // luoi + nhan truc y
    int buoc = max(1, (int)ceil((lmax - lmin) / 8));
    for (int e = (int)lmin; e <= (int)lmax; e += buoc) {
        double y = Y(pow(10, e));
        o << "<line x1='" << so(ox + L) << "' y1='" << so(y) << "' x2='" << so(ox + W - R) << "' y2='" << so(y) << "' stroke='#ddd'/>\n";
        o << "<text x='" << so(ox + L - 6) << "' y='" << so(y + 4) << "' text-anchor='end' font-size='10'>1e" << e << "</text>\n";
    }
    // nhan truc x
    double bx = (xmax - xmin) > 10 ? 5 : ((xmax - xmin) > 2 ? 1 : 0.1);
    if (xmax - xmin > 25) bx = 5;
    for (double x = ceil(xmin / bx - 1e-9) * bx; x <= xmax + 1e-9; x += bx) {
        char b[16]; snprintf(b, sizeof b, bx < 1 ? "%.1f" : "%.0f", fabs(x) < 1e-9 ? 0.0 : x);
        o << "<line x1='" << so(X(x)) << "' y1='" << so(oy + H - B) << "' x2='" << so(X(x)) << "' y2='" << so(oy + H - B + 4) << "' stroke='#333'/>\n";
        o << "<text x='" << so(X(x)) << "' y='" << so(oy + H - B + 16) << "' text-anchor='middle' font-size='10'>" << b << "</text>\n";
    }
    o << "<rect x='" << so(ox + L) << "' y='" << so(oy + T) << "' width='" << so(W - L - R) << "' height='" << so(H - T - B) << "' fill='none' stroke='#333'/>\n";
    o << "<text x='" << so(ox + (L + W - R) / 2) << "' y='" << so(oy + H - 6) << "' text-anchor='middle' font-size='11'>" << esc(nx) << "</text>\n";
    o << "<text transform='translate(" << so(ox + 12) << "," << so(oy + (T + H - B) / 2) << ") rotate(-90)' text-anchor='middle' font-size='11'>" << esc(ny) << "</text>\n";
    // cac duong
    for (auto& d : ds) {
        string dash = d.kieu == 1 ? " stroke-dasharray='6,4'" : (d.kieu == 2 ? " stroke-dasharray='2,3'" : "");
        string pts;
        for (auto& p : d.pt) if (p.second > 0) pts += so(X(p.first)) + "," + so(Y(p.second)) + " ";
        o << "<polyline points='" << pts << "' fill='none' stroke='" << d.mau << "' stroke-width='" << (d.kieu ? 1.3 : 1.4) << "'" << dash << "/>\n";
        if (d.kieu == 0)
            for (auto& p : d.pt) if (p.second > 0) {
                if (d.rong) o << "<rect x='" << so(X(p.first) - 3.5) << "' y='" << so(Y(p.second) - 3.5) << "' width='7' height='7' fill='white' stroke='" << d.mau << "' stroke-width='1.4'/>\n";
                else o << "<circle cx='" << so(X(p.first)) << "' cy='" << so(Y(p.second)) << "' r='3.5' fill='" << d.mau << "'/>\n";
            }
    }
    // chu thich ben duoi khung
    double ly = oy + H + 4;
    for (auto& d : ds) {
        string dash = d.kieu == 1 ? " stroke-dasharray='6,4'" : (d.kieu == 2 ? " stroke-dasharray='2,3'" : "");
        o << "<line x1='" << so(ox + L) << "' y1='" << so(ly) << "' x2='" << so(ox + L + 26) << "' y2='" << so(ly) << "' stroke='" << d.mau << "' stroke-width='1.6'" << dash << "/>\n";
        if (d.kieu == 0) {
            if (d.rong) o << "<rect x='" << so(ox + L + 9.5) << "' y='" << so(ly - 3.5) << "' width='7' height='7' fill='white' stroke='" << d.mau << "'/>\n";
            else o << "<circle cx='" << so(ox + L + 13) << "' cy='" << so(ly) << "' r='3.5' fill='" << d.mau << "'/>\n";
        }
        o << "<text x='" << so(ox + L + 32) << "' y='" << so(ly + 4) << "' font-size='10.5'>" << esc(d.nhan) << "</text>\n";
        ly += 15;
    }
    return (int)(ly - oy);
}

void ghiSvg(const string& ten, const string& tieuDe, int soKhung, double cao, const function<void(ostream&)>& ve) {
    ofstream o(ten);
    double w = 520 * soKhung + 20, h = cao + 40;
    o << "<svg xmlns='http://www.w3.org/2000/svg' width='" << so(w) << "' height='" << so(h) << "' viewBox='0 0 " << so(w) << " " << so(h)
      << "' font-family='DejaVu Sans, Arial, sans-serif'>\n<rect width='100%' height='100%' fill='white'/>\n";
    o << "<text x='" << so(w / 2) << "' y='16' text-anchor='middle' font-size='14' font-weight='bold'>" << esc(tieuDe) << "</text>\n";
    o << "<g transform='translate(10,24)'>\n";
    ve(o);
    o << "</g>\n</svg>\n";
}

const string DO = "#c0392b", XANH = "#1f6fb2", LUC = "#27ae60", XAM = "#7f8c8d", DEN = "#34495e";

Duong lay(const vector<Nhom>& d, const string& nhan, const string& mau, bool rong, const function<double(const Nhom&)>& y,
          bool theoN = true) {
    Duong r; r.nhan = nhan; r.mau = mau; r.rong = rong;
    for (auto& o : d) r.pt.push_back({theoN ? (double)o.n : stod(o.muc), y(o)});
    return r;
}
Duong ly(const string& nhan, const string& mau, int kieu, double x0, double x1, const function<double(double)>& f, bool nguyen = true) {
    Duong r; r.nhan = nhan; r.mau = mau; r.kieu = kieu;
    for (double x = x0; x <= x1 + 1e-9; x += nguyen ? 1 : (x1 - x0)) r.pt.push_back({x, f(x)});
    return r;
}

int main(int argc, char** argv) {
    string path = argc > 1 ? argv[1] : "ketqua_qlm.csv";
    auto rows = doc(path);
    auto out = tongHop(rows);
    int sai = 0, vuot = 0;
    for (auto& r : rows) { if (!r.dung) sai++; if (r.tt == "mitm" && r.ops > canOps(r.n)) vuot++; }
    printf("%zu lan do, %d lan SAI\nMITM vuot can ops: %d\n", rows.size(), sai, vuot);

    // ---- tong_hop_qlm.csv
    sort(out.begin(), out.end(), [](const Nhom& a, const Nhom& b) {
        if (a.serie != b.serie) return a.serie < b.serie;
        if (a.tt != b.tt) return a.tt < b.tt;
        if (a.loai != b.loai) return a.loai < b.loai;
        return stod(a.muc) < stod(b.muc);
    });
    {
        ofstream f("tong_hop_qlm.csv");
        f << "serie,loai,muc,thuat_toan,n,so_de,so_lan,dap_an_tb,nut_tb,nut_sd,so_sanh_tb,ops_tb,ops_sd,list_a_tb,list_b_tb,ms_tb,ms_sd\n";
        f << setprecision(10);
        for (auto& o : out) {
            f << o.serie << "," << o.loai << "," << o.muc << "," << o.tt << "," << o.n << "," << o.soDe << "," << o.soLan << "," << o.dapAn << ",";
            if (o.coNut) f << o.nutTb << "," << o.nutSd; else f << ",";
            f << ",";
            if (o.coSS) f << o.ssTb;
            f << ",";
            if (o.coOps) f << o.opsTb << "," << o.opsSd; else f << ",";
            f << ",";
            if (o.coLA) f << o.laTb;
            f << ",";
            if (o.coLB) f << o.lbTb;
            f << "," << o.msTb << "," << o.msSd << "\n";
        }
    }
    // ---- he_so_khop.txt : ln y = ln c + n ln b tren Serie A, n >= 14
    {
        ofstream f("he_so_khop.txt");
        f << "Khop log y = log c + n*log b tren Serie A (n >= 14)\n";
        struct M { string tt, lo, nhan; int loaiY; };   // loaiY: 0 nut, 1 ops, 2 ms
        vector<M> ms = {{"quay_lui", "R", "nut quay lui, ngau nhien", 0}, {"quay_lui", "W", "nut quay lui, xau nhat", 0},
                        {"quay_lui", "R", "thoi gian quay lui, ngau nhien", 2}, {"quay_lui", "W", "thoi gian quay lui, xau nhat", 2},
                        {"mitm", "R", "ops MITM, ngau nhien", 1}, {"mitm", "R", "thoi gian MITM, ngau nhien", 2},
                        {"mitm", "W", "thoi gian MITM, xau nhat", 2}};
        for (auto& m : ms) {
            vector<double> x, y;
            for (auto& o : chon(out, "A", m.lo, m.tt)) {
                double v = m.loaiY == 0 ? o.nutTb : (m.loaiY == 1 ? o.opsTb : o.msTb);
                if (o.n >= 14 && v > 0) { x.push_back(o.n); y.push_back(v); }
            }
            if (x.size() >= 3) {
                auto r = hoiQuyLog(x, y);
                char b[256]; snprintf(b, sizeof b, "%s: c = %.4g, co so b = %.4f, R2 = %.4f, %zu muc n\n", m.nhan.c_str(), r[0], r[1], r[2], x.size());
                f << b;
            }
        }
    }
    // ---- hinh A: tang n
    auto msF = [](const Nhom& o) { return o.msTb; };
    auto nutF = [](const Nhom& o) { return o.nutTb; };
    auto opsF = [](const Nhom& o) { return o.opsTb; };
    auto qlR = chon(out, "A", "R", "quay_lui"), qlW = chon(out, "A", "W", "quay_lui");
    auto miR = chon(out, "A", "R", "mitm"), miW = chon(out, "A", "W", "mitm");
    auto qhdR = chon(out, "A", "R", "qhd");
    {
        // he so ly thuyet c*2^n khop voi QL xau nhat, c*2^(n/2) khop voi MITM ngau nhien (n >= 22), trung binh nhan (tb log)
        double c1 = 0, c2 = 0; int k1 = 0, k2 = 0;
        for (auto& o : qlW) if (o.n >= 22) { c1 += log(o.msTb / pow(2.0, o.n)); k1++; }
        for (auto& o : miR) if (o.n >= 22) { c2 += log(o.msTb / pow(2.0, o.n / 2.0)); k2++; }
        c1 = k1 ? exp(c1 / k1) : 0; c2 = k2 ? exp(c2 / k2) : 0;
        ghiSvg("hinh_A.svg", "Serie A: tang n (g++ -O2, du lieu: ketqua_qlm.csv)", 3, 420, [&](ostream& o) {
            vector<Duong> t = { lay(qlR, "Quay lui cat nhanh (ngau nhien)", DO, false, msF), lay(qlW, "Quay lui cat nhanh (xau nhat)", DO, true, msF),
                               lay(miR, "Meet-in-the-middle (ngau nhien)", XANH, false, msF), lay(miW, "Meet-in-the-middle (xau nhat)", XANH, true, msF) };
        if (!qhdR.empty()) t.push_back(lay(qhdR, "Quy hoach dong (ngau nhien)", LUC, false, msF));
            if (c1 > 0) t.push_back(ly("ly thuyet c*2^n", XAM, 1, 10, 40, [&](double n) { return c1 * pow(2.0, n); }));
            if (c2 > 0) t.push_back(ly("ly thuyet c*2^(n/2)", DEN, 2, 10, 40, [&](double n) { return c2 * pow(2.0, n / 2); }));
            veKhung(o, 0, 0, "(a) Thoi gian", "n", "thoi gian (ms)", t, 8, 42, 1e-5, 1e6);
            veKhung(o, 520, 0, "(b) So nut cua quay lui", "n", "so nut",
                    {lay(qlR, "so nut quay lui (ngau nhien)", DO, false, nutF), lay(qlW, "so nut quay lui (xau nhat)", DO, true, nutF),
                     ly("cay day du 2^(n+1)-1", XAM, 1, 10, 40, [](double n) { return pow(2.0, n + 1) - 1; })}, 8, 42);
            veKhung(o, 1040, 0, "(c) So phep cua meet-in-the-middle", "n", "ops (ghi + dich con tro)",
                    {lay(miR, "ops MITM (ngau nhien)", XANH, false, opsF), lay(miW, "ops MITM (xau nhat)", XANH, true, opsF),
                     ly("can 3(2^h+2^(n-h))-4", XAM, 1, 10, 40, [](double n) { return canOps((ll)n); })}, 8, 42);
        });
    }
    // ---- hinh B: n = 30 co dinh, tang S
    {
        auto bq = chon(out, "B", "R", "quay_lui"), bm = chon(out, "B", "R", "mitm"), bqhd = chon(out, "B", "R", "qhd");
        ghiSvg("hinh_B.svg", "Serie B: n = 30 co dinh, tang S (g++ -O2, du lieu: ketqua_qlm.csv)", 2, 400, [&](ostream& o) {
            auto hang = [](const string& nhan, const string& mau, int kieu, double v) {
                Duong r; r.nhan = nhan; r.mau = mau; r.kieu = kieu; r.pt = { { 0.02, v },{ 0.75, v } }; return r; };
            vector<Duong> d1 = { lay(bq, "so nut quay lui", DO, false, nutF, false), lay(bm, "ops meet-in-the-middle", XANH, false, opsF, false) };
            if (!bqhd.empty()) d1.push_back(lay(bqhd, "ops quy hoach dong", LUC, false, opsF, false));
            d1.push_back(hang("cay day du 2^(n+1)-1", XAM, 1, pow(2.0, 31) - 1));
            d1.push_back(hang("can ops MITM", DEN, 2, canOps(30)));
            veKhung(o, 0, 0, "(a) So nut va so phep", "S / tong cac so", "so nut / ops", d1, 0, 0.8);
            vector<Duong> d2 = { lay(bq, "Quay lui cat nhanh", DO, false, msF, false), lay(bm, "Meet-in-the-middle", XANH, false, msF, false) };
            if (!bqhd.empty()) d2.push_back(lay(bqhd, "Quy hoach dong", LUC, false, msF, false));
            veKhung(o, 520, 0, "(b) Thoi gian", "S / tong cac so", "thoi gian (ms)", d2, 0, 0.8);
            });
    }
    // ---- hinh C: so lon
    {
        auto cq = chon(out, "C", "R", "quay_lui"), cm = chon(out, "C", "R", "mitm");
        ghiSvg("hinh_C.svg", "Serie C: so lon (a_i trong [1, 10^9], S = nua tong)", 2, 400, [&](ostream& o) {
            veKhung(o, 0, 0, "(a) Thoi gian (a_i den 10^9)", "n", "thoi gian (ms)",
                    {lay(cq, "Quay lui cat nhanh", DO, false, msF), lay(cm, "Meet-in-the-middle", XANH, false, msF)}, 8, 42);
            veKhung(o, 520, 0, "(b) So nut va so phep", "n", "so nut / ops",
                    {lay(cq, "so nut quay lui", DO, false, nutF), lay(cm, "ops meet-in-the-middle", XANH, true, opsF),
                     ly("cay day du 2^(n+1)-1", XAM, 1, 10, 40, [](double n) { return pow(2.0, n + 1) - 1; }),
                     ly("can ops MITM", DEN, 2, 10, 40, [](double n) { return canOps((ll)n); })}, 8, 42);
        });
    }
    puts("Da ghi hinh_A.svg, hinh_B.svg, hinh_C.svg, tong_hop_qlm.csv, he_so_khop.txt");
}
