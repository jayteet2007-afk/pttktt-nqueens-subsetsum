#include <filesystem>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <string>
#include <utility>
#include <vector>

using namespace std;
namespace fs = std::filesystem;

// Tra cứu đáp án chuẩn Q(n) của bài toán n quân hậu theo dãy OEIS A000170
long long layDapAnChuanOEIS(int n) {
    switch (n) {
        case 4:  return 2;
        case 5:  return 10;
        case 6:  return 4;
        case 7:  return 40;
        case 8:  return 92;
        case 9:  return 352;
        case 10: return 724;
        case 11: return 2680;
        case 12: return 14200;
        case 13: return 73712;
        case 14: return 365596;
        case 15: return 2279184;
        default: return -1;
    }
}

// Định dạng tên file có đệm số 0 ở đầu (ví dụ: count_n05.txt, find_n0008.txt)
string taoTenFile(const string& prefix, int n, int width) {
    ostringstream oss;
    oss << prefix << setw(width) << setfill('0') << n << ".txt";
    return oss.str();
}

int main() {
    // Tạo thư mục tests/ nếu chưa tồn tại
    fs::create_directories("tests");

    vector<string> manifest;

    // 1. Sinh 10 file dữ liệu cho Bài toán A: Đếm tất cả nghiệm (n = 5..14)
    // Cố định 5 seed để chạy lặp 5 lần đo thời gian trung bình & độ lệch chuẩn
    vector<unsigned int> seedsCount = {101, 102, 103, 104, 105};
    for (int n = 5; n <= 14; ++n) {
        string fname = taoTenFile("count_n", n, 2);
        ofstream fout("tests/" + fname);
        if (!fout.is_open()) {
            cerr << "[LOI] Khong the tao file: tests/" << fname << "\n";
            return 1;
        }
        fout << "COUNT\n";
        fout << n << "\n";
        fout << layDapAnChuanOEIS(n) << "\n";
        fout << seedsCount.size() << "\n";
        for (size_t i = 0; i < seedsCount.size(); ++i) {
            fout << seedsCount[i] << (i + 1 < seedsCount.size() ? " " : "\n");
        }
        manifest.push_back(fname);
    }

    // 2. Sinh 9 file dữ liệu cho Bài toán B: Tìm 1 nghiệm hợp lệ (tới n = 1000)
    // Cố định 30 mã seed để đảm bảo tính tái lập (reproducibility) cho Las Vegas
    vector<int> largeNList = {8, 12, 16, 20, 30, 50, 100, 200, 1000};
    vector<unsigned int> seedsFind;
    for (unsigned int i = 1; i <= 30; ++i) {
        seedsFind.push_back(202600 + i);
    }

    for (int n : largeNList) {
        string fname = taoTenFile("find_n", n, 4);
        ofstream fout("tests/" + fname);
        if (!fout.is_open()) {
            cerr << "[LOI] Khong the tao file: tests/" << fname << "\n";
            return 1;
        }
        fout << "FIND_ONE\n";
        fout << n << "\n";
        fout << 1 << "\n"; // Kỳ vọng tìm được 1 nghiệm hợp lệ
        fout << seedsFind.size() << "\n";
        for (size_t i = 0; i < seedsFind.size(); ++i) {
            fout << seedsFind[i] << (i + 1 < seedsFind.size() ? " " : "\n");
        }
        manifest.push_back(fname);
    }

    // 3. Ghi file mục lục tổng tests/danh_sach_test.txt để chay_thuc_nghiem.cpp tự nạp
    ofstream fList("tests/danh_sach_test.txt");
    if (!fList.is_open()) {
        cerr << "[LOI] Khong the tao file muc luc: tests/danh_sach_test.txt\n";
        return 1;
    }
    fList << manifest.size() << "\n";
    for (const string& fname : manifest) {
        fList << fname << "\n";
    }

    cout << "Da sinh thanh cong " << manifest.size()
         << " file du lieu trong thu muc 'tests/' bang C++!\n";
    cout << "File muc luc tong: tests/danh_sach_test.txt\n";
    return 0;
}
