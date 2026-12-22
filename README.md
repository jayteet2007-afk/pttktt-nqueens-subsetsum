# Đồ án Phân tích & Thiết kế Thuật toán: N-Quân Hậu & Tổng Tập Con

Kho lưu trữ mã nguồn, bộ dữ liệu kiểm thử và kết quả thực nghiệm cho hai bài toán trong đồ án môn Phân tích và Thiết kế Thuật toán.

## 1. Cấu trúc kho mã nguồn & Tài liệu chi tiết

| Thư mục | Nội dung | Hướng dẫn chi tiết |
| :--- | :--- | :--- |
| `01_NQuanHau/` | Mã nguồn (`tao_du_lieu.cpp`, `chay_thuc_nghiem.cpp`, `tao_bang_tong_hop.py`, `ve_nquan_hau.py`), bộ test `tests/` và kết quả trong `result/` | [Đọc `README_nquanhau.txt`](./01_NQuanHau/README_nquanhau.txt) |
| `02_TongTapCon/` | Mã nguồn (`sinh_test.cpp`, `quay_lui_mitm.cpp`, `ve_do_thi.cpp`), bộ test `data/tests_qlm/` và kết quả trong `result/` | [Đọc `README_tong_tap_con_QL_MITM.md`](./02_TongTapCon/README_tong_tap_con_QL_MITM.md) |
| `bieu_do_chung/` | Script `ve_so_sanh_chung.py` và 2 biểu đồ PNG so sánh tổng hợp | Xem lệnh chạy ở Mục 3 |

## 2. Môi trường thực nghiệm tham chiếu

- **Hệ điều hành:** Windows 11
- **Cấu hình:** AMD Ryzen 7 6800H, 16 GB DDR5 RAM
- **Trình biên dịch:** `g++ 16.2.0` (`-O2 -std=c++17`)
- **Python 3:** `pandas`, `matplotlib`, `openpyxl`

## 3. Chạy nhanh toàn bộ đồ án (từ thư mục gốc)

### Bài 1: N-Quân Hậu

```powershell
cd 01_NQuanHau
g++ -O2 -std=c++17 tao_du_lieu.cpp -o tao_du_lieu.exe
g++ -O2 -std=c++17 chay_thuc_nghiem.cpp -o chay_thuc_nghiem.exe
.\chay_thuc_nghiem.exe
python tao_bang_tong_hop.py --csv ketqua_thuc_nghiem.csv --out result\bang_tong_hop_bao_cao.xlsx
python ve_nquan_hau.py --csv ketqua_thuc_nghiem.csv --out result --cpu "AMD Ryzen 7 6800H" --cc "g++ 16.2.0"
```

### Bài 2: Tổng Tập Con

```powershell
cd ..\02_TongTapCon
g++ -O2 -std=c++17 quay_lui_mitm.cpp -o quay_lui_mitm.exe
g++ -O2 -std=c++17 ve_do_thi.cpp -o ve_do_thi.exe
.\quay_lui_mitm.exe bench data\tests_qlm\danh_sach.txt result\ketqua_qlm.csv
cd result
..\ve_do_thi.exe ketqua_qlm.csv
```

### Biểu đồ so sánh chung

```powershell
cd ..\..\bieu_do_chung
python ve_so_sanh_chung.py --nq ..\01_NQuanHau\ketqua_thuc_nghiem.csv --sub ..\02_TongTapCon\result\ketqua_qlm.csv --out .
```
