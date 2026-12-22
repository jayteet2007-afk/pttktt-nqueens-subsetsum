#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <random>
#include <string>
#include <vector>

using namespace std;

// Ngưỡng kích thước an toàn để chạy thực nghiệm nhanh, tránh treo máy
constexpr int MAX_N_VET_CAN = 11;          // Vét cạn chạy tới n = 11 (n = 12 mất ~1.3 tỷ nút)
constexpr int MAX_N_QUAY_LUI_1NGHIEM = 30; // Quay lui tìm 1 nghiệm chạy tới n = 30
constexpr int MAX_N_LAS_VEGAS_THUAN = 200; // Las Vegas thuần chạy tới n = 200
constexpr long long BUDGET_HYBRID = 100000; // Ngân sách tối đa 100.000 nút cho pha 2 của Las Vegas lai
// Hai biến thể PHỤ (không có trong báo cáo, báo cáo chỉ có 3 chiến lược: vét cạn / quay lui / Las Vegas).
// Mặc định TẮT để CSV chỉ chứa các thuật toán của báo cáo. Đặt true nếu muốn đo thêm.
// Lưu ý: Las Vegas lai tối ưu ở n=1000 có thể chạy rất lâu (xác suất pha 1 qua được 988 hàng rất nhỏ).
constexpr bool CHAY_THEM_BIEN_THE = false;
constexpr double THOI_GIAN_TOI_THIEU_MS = 2.0; // mỗi phép đo lặp lại đủ lâu để vượt độ phân giải đồng hồ

struct TestCase {
    string filename;
    string mode;        // "COUNT" hoặc "FIND_ONE"
    int n = 0;
    long long expected = 0;
    int runs = 0;
    vector<uint32_t> seeds;
};

struct Metrics {
    long long nodes = 0;
    long long ops = 0;
    long long restarts = 0;
    size_t memBytes = 0; // Ước lượng bộ nhớ phụ trợ sử dụng (Bytes)
};

// Đọc dữ liệu từ 1 file trong thư mục tests/
bool docFileTest(const string& filepath, const string& filename, TestCase& tc) {
    ifstream fin(filepath);
    if (!fin.is_open()) return false;
    tc.filename = filename;
    if (!(fin >> tc.mode >> tc.n >> tc.expected >> tc.runs)) return false;
    tc.seeds.resize(tc.runs);
    for (int i = 0; i < tc.runs; ++i) {
        fin >> tc.seeds[i];
    }
    return true;
}

// Hàm thẩm định độc lập: kiểm tra nghiệm pos[0..n-1] có hợp lệ 100% hay không
bool kiemTraNghiemHopLe(const vector<int>& pos) {
    int n = static_cast<int>(pos.size());
    vector<bool> col(n, false), d1(2 * n, false), d2(2 * n, false);
    for (int r = 0; r < n; ++r) {
        int c = pos[r];
        if (c < 0 || c >= n) return false;
        if (col[c] || d1[r + c] || d2[r - c + n - 1]) return false;
        col[c] = d1[r + c] = d2[r - c + n - 1] = true;
    }
    return true;
}

// ============================================================================
// GIẢI THUẬT 1: VÉT CẠN (DUYỆT HOÁN VỊ n! VÀ KIỂM TRA ĐƯỜNG CHÉO Ở LÁ)
// ============================================================================
template <bool CountMode>
long long vetCanDem(int n, Metrics& m) {
    if constexpr (CountMode) {
        m.nodes = 0;
        m.ops = 0;
        m.restarts = 0;
        m.memBytes = sizeof(int) * n + (n + 7) / 8;
    }
    vector<int> pos(n);
    vector<bool> usedCol(n, false);
    long long solutions = 0;

    auto dfs = [&](auto& self, int r) -> void {
        if constexpr (CountMode) m.nodes++;
        if (r == n) {
            bool ok = true;
            for (int i = 0; i < n - 1; ++i) {
                for (int j = i + 1; j < n; ++j) {
                    if constexpr (CountMode) m.ops++;
                    if (abs(pos[i] - pos[j]) == (j - i)) {
                        ok = false;
                    }
                }
            }
            if (ok) solutions++;
            return;
        }
        for (int c = 0; c < n; ++c) {
            if (!usedCol[c]) {
                usedCol[c] = true;
                pos[r] = c;
                self(self, r + 1);
                usedCol[c] = false;
            }
        }
    };

    dfs(dfs, 0);
    return solutions;
}

// ============================================================================
// GIẢI THUẬT 2A: QUAY LUI DÙNG 3 MẢNG ĐÁNH DẤU (CỘT, CHÉO PHỤ, CHÉO CHÍNH)
// ============================================================================
template <bool CountMode>
long long quayLuiMangDem(int n, Metrics& m) {
    if constexpr (CountMode) {
        m.nodes = 0;
        m.ops = 0;
        m.restarts = 0;
        m.memBytes = (5 * n + 7) / 8; // 3 mảng bit-packed bool: n + 2n + 2n
    }
    vector<bool> col(n, false), d1(2 * n, false), d2(2 * n, false);
    long long solutions = 0;

    auto dfs = [&](auto& self, int r) -> void {
        if constexpr (CountMode) m.nodes++;
        if (r == n) {
            solutions++;
            return;
        }
        for (int c = 0; c < n; ++c) {
            if constexpr (CountMode) m.ops++;
            if (!col[c] && !d1[r + c] && !d2[r - c + n - 1]) {
                col[c] = d1[r + c] = d2[r - c + n - 1] = true;
                self(self, r + 1);
                col[c] = d1[r + c] = d2[r - c + n - 1] = false;
            }
        }
    };

    dfs(dfs, 0);
    return solutions;
}

template <bool CountMode>
bool quayLuiMangTim1(int n, vector<int>& pos, Metrics& m) {
    if constexpr (CountMode) {
        m.nodes = 0;
        m.ops = 0;
        m.restarts = 0;
        m.memBytes = sizeof(int) * n + (5 * n + 7) / 8;
    }
    pos.assign(n, -1);
    vector<bool> col(n, false), d1(2 * n, false), d2(2 * n, false);

    auto dfs = [&](auto& self, int r) -> bool {
        if constexpr (CountMode) m.nodes++;
        if (r == n) return true;
        for (int c = 0; c < n; ++c) {
            if constexpr (CountMode) m.ops++;
            if (!col[c] && !d1[r + c] && !d2[r - c + n - 1]) {
                pos[r] = c;
                col[c] = d1[r + c] = d2[r - c + n - 1] = true;
                if (self(self, r + 1)) return true;
                col[c] = d1[r + c] = d2[r - c + n - 1] = false;
            }
        }
        return false;
    };

    return dfs(dfs, 0);
}

// ============================================================================
// GIẢI THUẬT 2B: QUAY LUI BITMASK (TỐI ƯU THANH GHI 64-BIT, HỖ TRỢ n <= 62)
// ============================================================================
template <bool CountMode>
long long quayLuiBitmaskDem(int n, Metrics& m) {
    if constexpr (CountMode) {
        m.nodes = 0;
        m.ops = 0;
        m.restarts = 0;
        m.memBytes = sizeof(uint64_t) * 4; // 32 bytes cố định O(1)
    }
    const uint64_t fullMask = (1ULL << n) - 1ULL;
    long long solutions = 0;

    auto dfs = [&](auto& self, int r, uint64_t cols, uint64_t ld, uint64_t rd) -> void {
        if constexpr (CountMode) m.nodes++;
        if (r == n) {
            solutions++;
            return;
        }
        uint64_t avail = fullMask & ~(cols | ld | rd);
        while (avail) {
            if constexpr (CountMode) m.ops++;
            uint64_t bit = avail & (~avail + 1ULL);
            avail ^= bit;
            self(self, r + 1, cols | bit, (ld | bit) << 1, (rd | bit) >> 1);
        }
    };

    dfs(dfs, 0, 0ULL, 0ULL, 0ULL);
    return solutions;
}

// ============================================================================
// GIẢI THUẬT 2C (NÂNG CẤP): QUAY LUI BITMASK KHAI THÁC ĐỐI XỨNG BÀN CỜ (GIẢM ~50%)
// ============================================================================
template <bool CountMode>
long long quayLuiBitmaskDoiXungDem(int n, Metrics& m) {
    if constexpr (CountMode) {
        m.nodes = 0;
        m.ops = 0;
        m.restarts = 0;
        m.memBytes = sizeof(uint64_t) * 4; // 32 bytes cố định O(1)
    }
    if (n == 1) return 1;
    const uint64_t fullMask = (1ULL << n) - 1ULL;
    long long halfSolutions = 0;
    long long midSolutions = 0;

    auto dfs = [&](auto& self, int r, uint64_t cols, uint64_t ld, uint64_t rd, long long& target) -> void {
        if constexpr (CountMode) m.nodes++;
        if (r == n) {
            target++;
            return;
        }
        uint64_t avail = fullMask & ~(cols | ld | rd);
        while (avail) {
            if constexpr (CountMode) m.ops++;
            uint64_t bit = avail & (~avail + 1ULL);
            avail ^= bit;
            self(self, r + 1, cols | bit, (ld | bit) << 1, (rd | bit) >> 1, target);
        }
    };

    // Chỉ duyệt nửa bên trái của hàng 0 (c từ 0 đến n/2 - 1), sau đó nhân đôi
    for (int c = 0; c < n / 2; ++c) {
        if constexpr (CountMode) m.ops++;
        uint64_t bit = 1ULL << c;
        dfs(dfs, 1, bit, bit << 1, bit >> 1, halfSolutions);
    }

    // Nếu n lẻ, duyệt thêm cột chính giữa ở hàng 0
    if (n % 2 == 1) {
        if constexpr (CountMode) m.ops++;
        uint64_t bit = 1ULL << (n / 2);
        dfs(dfs, 1, bit, bit << 1, bit >> 1, midSolutions);
    }

    return halfSolutions * 2 + midSolutions;
}

template <bool CountMode>
bool quayLuiBitmaskTim1(int n, vector<int>& pos, Metrics& m) {
    if constexpr (CountMode) {
        m.nodes = 0;
        m.ops = 0;
        m.restarts = 0;
        m.memBytes = sizeof(int) * n + sizeof(uint64_t) * 4;
    }
    pos.assign(n, -1);
    const uint64_t fullMask = (1ULL << n) - 1ULL;

    auto dfs = [&](auto& self, int r, uint64_t cols, uint64_t ld, uint64_t rd) -> bool {
        if constexpr (CountMode) m.nodes++;
        if (r == n) return true;
        uint64_t avail = fullMask & ~(cols | ld | rd);
        while (avail) {
            if constexpr (CountMode) m.ops++;
            uint64_t bit = avail & (~avail + 1ULL);
            avail ^= bit;
            pos[r] = __builtin_ctzll(bit);
            if (self(self, r + 1, cols | bit, (ld | bit) << 1, (rd | bit) >> 1)) {
                return true;
            }
        }
        return false;
    };

    return dfs(dfs, 0, 0ULL, 0ULL, 0ULL);
}

// ============================================================================
// GIẢI THUẬT 3A: LAS VEGAS THUẦN (ĐẶT NGẪU NHIÊN TOÀN BỘ n HÀNG)
// ============================================================================
template <bool CountMode>
bool lasVegasThuan(int n, uint32_t seed, vector<int>& pos, Metrics& m) {
    if constexpr (CountMode) {
        m.nodes = 0;
        m.ops = 0;
        m.restarts = 0;
        m.memBytes = sizeof(int) * 2 * n + (5 * n + 7) / 8;
    }
    mt19937 rng(seed);
    pos.assign(n, -1);
    vector<bool> col(n), d1(2 * n), d2(2 * n);
    vector<int> safeCols;
    safeCols.reserve(n);

    while (true) {
        fill(col.begin(), col.end(), false);
        fill(d1.begin(), d1.end(), false);
        fill(d2.begin(), d2.end(), false);
        bool deadEnd = false;

        for (int r = 0; r < n; ++r) {
            safeCols.clear();
            for (int c = 0; c < n; ++c) {
                if constexpr (CountMode) m.ops++;
                if (!col[c] && !d1[r + c] && !d2[r - c + n - 1]) {
                    safeCols.push_back(c);
                }
            }
            if (safeCols.empty()) {
                deadEnd = true;
                break;
            }
            uniform_int_distribution<int> dist(0, static_cast<int>(safeCols.size()) - 1);
            int chosen = safeCols[dist(rng)];
            pos[r] = chosen;
            col[chosen] = d1[r + chosen] = d2[r - chosen + n - 1] = true;
            if constexpr (CountMode) m.nodes++;
        }

        if (!deadEnd) return true;
        if constexpr (CountMode) m.restarts++;
    }
}

// ============================================================================
// GIẢI THUẬT 3B: LAS VEGAS LAI GỐC (85% HÀNG ĐẦU NGẪU NHIÊN + 15% QUAY LUI)
// ============================================================================
template <bool CountMode>
bool lasVegasLai(int n, uint32_t seed, vector<int>& pos, Metrics& m) {
    if constexpr (CountMode) {
        m.nodes = 0;
        m.ops = 0;
        m.restarts = 0;
        m.memBytes = sizeof(int) * 2 * n + (5 * n + 7) / 8;
    }
    mt19937 rng(seed);
    pos.assign(n, -1);
    const int k = static_cast<int>(ceil(0.85 * n));
    vector<bool> col(n), d1(2 * n), d2(2 * n);
    vector<int> safeCols;
    safeCols.reserve(n);

    while (true) {
        fill(col.begin(), col.end(), false);
        fill(d1.begin(), d1.end(), false);
        fill(d2.begin(), d2.end(), false);
        bool okPhase1 = true;

        for (int r = 0; r < k; ++r) {
            safeCols.clear();
            for (int c = 0; c < n; ++c) {
                if constexpr (CountMode) m.ops++;
                if (!col[c] && !d1[r + c] && !d2[r - c + n - 1]) {
                    safeCols.push_back(c);
                }
            }
            if (safeCols.empty()) {
                okPhase1 = false;
                break;
            }
            uniform_int_distribution<int> dist(0, static_cast<int>(safeCols.size()) - 1);
            int chosen = safeCols[dist(rng)];
            pos[r] = chosen;
            col[chosen] = d1[r + chosen] = d2[r - chosen + n - 1] = true;
            if constexpr (CountMode) m.nodes++;
        }

        if (!okPhase1) {
            if constexpr (CountMode) m.restarts++;
            continue;
        }

        long long budget = BUDGET_HYBRID;
        auto dfs = [&](auto& self, int r) -> bool {
            if (budget-- <= 0) return false;
            if constexpr (CountMode) m.nodes++;
            if (r == n) return true;
            for (int c = 0; c < n; ++c) {
                if constexpr (CountMode) m.ops++;
                if (!col[c] && !d1[r + c] && !d2[r - c + n - 1]) {
                    pos[r] = c;
                    col[c] = d1[r + c] = d2[r - c + n - 1] = true;
                    if (self(self, r + 1)) return true;
                    col[c] = d1[r + c] = d2[r - c + n - 1] = false;
                }
            }
            return false;
        };

        if (dfs(dfs, k)) return true;
        if constexpr (CountMode) m.restarts++;
    }
}

// ============================================================================
// GIẢI THUẬT 3C (NÂNG CẤP): LAS VEGAS LAI TỐI ƯU ĐỘ SÂU ĐUÔI & CẮT TỈA SỚM
// Chừa cố định tối đa TAIL_ROWS = 12 hàng cuối cho Pha 2 (thay vì 0.15*n quá sâu)
// ============================================================================
template <bool CountMode>
bool lasVegasLaiToiUu(int n, uint32_t seed, vector<int>& pos, Metrics& m) {
    if constexpr (CountMode) {
        m.nodes = 0;
        m.ops = 0;
        m.restarts = 0;
        m.memBytes = sizeof(int) * 2 * n + (5 * n + 7) / 8;
    }
    mt19937 rng(seed);
    pos.assign(n, -1);
    const int k = max(0, n - 12); // Chỉ để lại 12 hàng cuối cho Quay lui vét nhanh
    vector<bool> col(n), d1(2 * n), d2(2 * n);
    vector<int> safeCols;
    safeCols.reserve(n);

    while (true) {
        fill(col.begin(), col.end(), false);
        fill(d1.begin(), d1.end(), false);
        fill(d2.begin(), d2.end(), false);
        bool okPhase1 = true;

        for (int r = 0; r < k; ++r) {
            safeCols.clear();
            for (int c = 0; c < n; ++c) {
                if constexpr (CountMode) m.ops++;
                if (!col[c] && !d1[r + c] && !d2[r - c + n - 1]) {
                    safeCols.push_back(c);
                }
            }
            if (safeCols.empty()) {
                okPhase1 = false;
                break;
            }
            uniform_int_distribution<int> dist(0, static_cast<int>(safeCols.size()) - 1);
            int chosen = safeCols[dist(rng)];
            pos[r] = chosen;
            col[chosen] = d1[r + chosen] = d2[r - chosen + n - 1] = true;
            if constexpr (CountMode) m.nodes++;
        }

        if (!okPhase1) {
            if constexpr (CountMode) m.restarts++;
            continue;
        }

        long long budget = 5000; // Ngân sách gọn nhẹ cho 12 hàng cuối
        auto dfs = [&](auto& self, int r) -> bool {
            if (budget-- <= 0) return false;
            if constexpr (CountMode) m.nodes++;
            if (r == n) return true;
            for (int c = 0; c < n; ++c) {
                if constexpr (CountMode) m.ops++;
                if (!col[c] && !d1[r + c] && !d2[r - c + n - 1]) {
                    pos[r] = c;
                    col[c] = d1[r + c] = d2[r - c + n - 1] = true;
                    if (self(self, r + 1)) return true;
                    col[c] = d1[r + c] = d2[r - c + n - 1] = false;
                }
            }
            return false;
        };

        if (dfs(dfs, k)) return true;
        if constexpr (CountMode) m.restarts++;
    }
}

void ghiDongCSV(ofstream& fout, const TestCase& tc, const string& algo, int runIdx,
                uint32_t seed, long long result, bool valid, const Metrics& m, double ms) {
    double nsPerOp = (m.ops > 0) ? (ms * 1e6 / static_cast<double>(m.ops)) : 0.0;
    fout << tc.filename << ","
         << tc.mode << ","
         << tc.n << ","
         << algo << ","
         << runIdx << ","
         << seed << ","
         << result << ","
         << (valid ? "DUNG" : "SAI") << ","
         << m.nodes << ","
         << m.ops << ","
         << m.restarts << ","
         << m.memBytes << ","
         << fixed << setprecision(6) << ms << ","
         << fixed << setprecision(2) << nsPerOp << "\n";
}

// Đo thời gian trung bình 1 lần gọi: lặp f() tới khi tổng >= THOI_GIAN_TOI_THIEU_MS.
// Các thuật toán đều tất định theo seed nên lặp lại cho cùng kết quả.
template <class F>
double doMs(F f, long long& kq) {
    using clk = chrono::steady_clock;
    long long reps = 0;
    double tong = 0;
    auto t1 = clk::now();
    do {
        kq = f();
        ++reps;
        tong = chrono::duration<double, milli>(clk::now() - t1).count();
    } while (tong < THOI_GIAN_TOI_THIEU_MS);
    return tong / static_cast<double>(reps);
}

int soSai = 0;

// Đếm nghiệm: cnt = bản <true> (đếm nodes/ops), fast = bản <false> (đo thời gian)
template <class C, class Fa>
void chayCount(ofstream& fout, const TestCase& tc, const string& ten, C cnt, Fa fast) {
    Metrics m, dummy;
    long long kqDem = cnt(tc.n, m);
    fast(tc.n, dummy); // warm-up
    for (int r = 0; r < tc.runs; ++r) {
        long long kq = 0;
        double ms = doMs([&] { return fast(tc.n, dummy); }, kq);
        bool dung = (kq == tc.expected) && (kqDem == tc.expected);
        if (!dung) ++soSai;
        ghiDongCSV(fout, tc, ten, r + 1, tc.seeds[r], kq, dung, m, ms);
    }
    cout << "  " << ten << " xong\n";
}

// Tìm 1 nghiệm: cnt/fast có chữ ký (n, seed, pos, Metrics&) -> bool; nghiệm luôn được kiểm tra độc lập
template <class C, class Fa>
void chayFind(ofstream& fout, const TestCase& tc, const string& ten, C cnt, Fa fast) {
    for (int r = 0; r < tc.runs; ++r) {
        uint32_t sd = tc.seeds[r];
        Metrics m, dummy;
        vector<int> sol;
        bool ok = cnt(tc.n, sd, sol, m);
        bool valid = ok && kiemTraNghiemHopLe(sol);
        long long kq = 0;
        double ms = doMs([&] { vector<int> s2; return (long long)fast(tc.n, sd, s2, dummy); }, kq);
        if (!valid || kq != 1) ++soSai;
        ghiDongCSV(fout, tc, ten, r + 1, sd, valid ? 1 : 0, valid, m, ms);
    }
    cout << "  " << ten << " xong\n";
}

int main() {
    ifstream fManifest("tests/danh_sach_test.txt");
    if (!fManifest.is_open()) {
        cerr << "[LOI] Khong tim thay 'tests/danh_sach_test.txt'. Hay chay tao_du_lieu.exe truoc!\n";
        return 1;
    }
    int totalFiles = 0;
    fManifest >> totalFiles;

    ofstream fout("ketqua_thuc_nghiem.csv");
    fout << "file_test,che_do,n,giai_thuat,luot_chay,seed,ket_qua,kiem_chung,nodes,ops,restarts,bo_nho_bytes,thoi_gian_ms,ns_per_op\n";

    for (int idx = 0; idx < totalFiles; ++idx) {
        string fname;
        fManifest >> fname;
        TestCase tc;
        if (!docFileTest("tests/" + fname, fname, tc)) { cerr << "[CANH BAO] bo qua " << fname << "\n"; continue; }
        cout << fname << " (" << tc.mode << ", n=" << tc.n << ")" << endl;

        if (tc.mode == "COUNT") {
            if (tc.n <= MAX_N_VET_CAN)
                chayCount(fout, tc, "VetCan",
                          [](int n, Metrics& m) { return vetCanDem<true>(n, m); },
                          [](int n, Metrics& m) { return vetCanDem<false>(n, m); });
            chayCount(fout, tc, "QuayLuiMang",
                      [](int n, Metrics& m) { return quayLuiMangDem<true>(n, m); },
                      [](int n, Metrics& m) { return quayLuiMangDem<false>(n, m); });
            chayCount(fout, tc, "QuayLuiBitmask",
                      [](int n, Metrics& m) { return quayLuiBitmaskDem<true>(n, m); },
                      [](int n, Metrics& m) { return quayLuiBitmaskDem<false>(n, m); });
            if (CHAY_THEM_BIEN_THE)
                chayCount(fout, tc, "QuayLuiBitmask_DoiXung",
                          [](int n, Metrics& m) { return quayLuiBitmaskDoiXungDem<true>(n, m); },
                          [](int n, Metrics& m) { return quayLuiBitmaskDoiXungDem<false>(n, m); });
        } else if (tc.mode == "FIND_ONE") {
            if (tc.n <= MAX_N_QUAY_LUI_1NGHIEM) {
                chayFind(fout, tc, "QuayLuiMang_1N",
                         [](int n, uint32_t, vector<int>& p, Metrics& m) { return quayLuiMangTim1<true>(n, p, m); },
                         [](int n, uint32_t, vector<int>& p, Metrics& m) { return quayLuiMangTim1<false>(n, p, m); });
                chayFind(fout, tc, "QuayLuiBitmask_1N",
                         [](int n, uint32_t, vector<int>& p, Metrics& m) { return quayLuiBitmaskTim1<true>(n, p, m); },
                         [](int n, uint32_t, vector<int>& p, Metrics& m) { return quayLuiBitmaskTim1<false>(n, p, m); });
            }
            if (tc.n <= MAX_N_LAS_VEGAS_THUAN)
                chayFind(fout, tc, "LasVegasThuan",
                         [](int n, uint32_t s, vector<int>& p, Metrics& m) { return lasVegasThuan<true>(n, s, p, m); },
                         [](int n, uint32_t s, vector<int>& p, Metrics& m) { return lasVegasThuan<false>(n, s, p, m); });
            chayFind(fout, tc, "LasVegasLai",
                     [](int n, uint32_t s, vector<int>& p, Metrics& m) { return lasVegasLai<true>(n, s, p, m); },
                     [](int n, uint32_t s, vector<int>& p, Metrics& m) { return lasVegasLai<false>(n, s, p, m); });
            if (CHAY_THEM_BIEN_THE)
                chayFind(fout, tc, "LasVegasLai_ToiUu",
                         [](int n, uint32_t s, vector<int>& p, Metrics& m) { return lasVegasLaiToiUu<true>(n, s, p, m); },
                         [](int n, uint32_t s, vector<int>& p, Metrics& m) { return lasVegasLaiToiUu<false>(n, s, p, m); });
        }
    }
    cout << "\nHoan tat. So dong KIEM CHUNG = SAI: " << soSai << "\nKet qua: ketqua_thuc_nghiem.csv\n";
    return soSai == 0 ? 0 : 2;
}
