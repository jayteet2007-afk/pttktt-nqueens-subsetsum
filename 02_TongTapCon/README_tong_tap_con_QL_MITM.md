# Tổng tập con: Quay lui cắt nhánh , Quy hoạch động và Meet-in-the-middle (Đề 15)

Bộ thử nghiệm cho Quay lui cắt nhánh và Meet-in-the-middle (MITM) trên bài toán đếm số tập con có tổng đúng bằng S. Chế độ đo của chương trình **đo luôn Quy hoạch động** trên cùng các tệp test, để có số liệu ba giải thuật trên cùng một bộ dữ liệu (dùng cho hình so sánh chung). Dữ liệu là **các tệp có sẵn** trong `tests/`, không nhập tay.

## 1. Bài toán

Cho n số nguyên dương a₁…aₙ và số nguyên S ≥ 1. Đếm số tập con (tính theo vị trí) có tổng đúng bằng S.

- **Quay lui cắt nhánh:** sắp giảm dần, cắt khi tổng hiện tại vượt S hoặc cộng hết phần còn lại vẫn thiếu S. Nhiều nhất 2ⁿ⁺¹ − 1 nút.
- **Meet-in-the-middle:** chia đôi dãy, sinh tổng con mỗi nửa theo thứ tự tăng (trộn có sắp xếp), ghép bằng hai con trỏ. Thời gian và bộ nhớ khoảng O(2^(n/2)).
- **Quy hoạch động (chỉ để so sánh):** Θ(n·S) thời gian, Θ(S) bộ nhớ, đo cho Serie A khi S ≤ 60 000 000.

## 2. Cấu trúc thư mục

```
tong_tap_con_QL_MITM/
├── sinh_test.cpp          sinh thư mục tests/ (C++, bộ sinh số cố định seed)
├── quay_lui_mitm.cpp      các giải thuật, kiểm thử tự động, chế độ chạy và đo (C++)
├── ve_do_thi.cpp          đọc CSV, xuất hinh_A/B/C.svg, tong_hop_qlm.csv, he_so_khop.txt (C++)
├── chay_tat_ca.cpp        chạy cả quy trình bằng một lệnh (tùy chọn)
├── README_tong_tap_con_QL_MITM.md   tệp này
├── tests/                 139 tệp test và danh_sach.txt
└── (sau khi chạy) ketqua_qlm.csv, tong_hop_qlm.csv, he_so_khop.txt, hinh_A.svg, hinh_B.svg, hinh_C.svg
```

## 3. Môi trường

- Máy đo: **AMD Ryzen 7 6800H, RAM 16 GB DDR5, Windows 11**.
- Trình biên dịch: g++ (Rev7, Built by MSYS2 project) 16.2.0, `-O2 -std=c++17 -Wall -Wextra`.
- Toàn bộ giải thuật, sinh test, đo và vẽ SVG viết bằng C++17. Python chỉ dùng cho hình so sánh chung (`ve_so_sanh_chung.py`, xem README tổng).
- Số nút, số phép toán và đáp án **không phụ thuộc máy**; số mili-giây phải đo lại trên máy ở trên.

## 4. Dữ liệu thử nghiệm (`tests_qlm/`)

Mỗi tệp: dòng 1 là `n S`, dòng 2 là n số aᵢ. `tests/danh_sach.txt` mỗi dòng: `ten_tep serie loai muc so_lan chay_QL chay_MITM`.

| Nhóm | Nội dung | Số tệp |
| --- | --- | --- |
| `A_R_*` | Serie A, dữ liệu ngẫu nhiên R, n = 10..40, 5 bộ mỗi mức | 45 |
| `A_W_*` | Serie A, dữ liệu xấu W: aᵢ = 2, 4, …, 2n, S lẻ nên không đạt được; mỗi n một tệp (n = 10..40) | 9 |
| `B_*` | Serie B, n = 30, S = f·tổng với f từ 0,02 đến 0,75 | 40 |
| `C_*` | Serie C, aᵢ đến 10⁹ (S rất lớn) | 45 |

Dữ liệu W là trường hợp xấu cho Quay lui (không cắt sớm được); nó khác bộ dữ liệu "mọi aᵢ = 1" của phần đo riêng Quy hoạch động. Quay lui chỉ chạy tới n = 38 (n = 40 quá lâu, chỉ MITM và Quy hoạch động chạy); MITM chạy tới n = 40.

## 5. Cách chạy (Windows, cmd hoặc PowerShell)

Gõ từng lệnh, đợi xong rồi mới gõ lệnh tiếp (dùng `.\` để chạy được cả trên PowerShell và cmd).

```powershell
g++ -O2 -std=c++17 -Wall -Wextra quay_lui_mitm.cpp -o qlm.exe
g++ -O2 -std=c++17 -Wall -Wextra sinh_test.cpp -o sinh_test.exe
g++ -O2 -std=c++17 -Wall -Wextra ve_do_thi.cpp -o ve_do_thi.exe
.\qlm.exe test
.\qlm.exe demo
.\qlm.exe bench tests_qlm/danh_sach.txt ketqua_qlm.csv
.\ve_do_thi.exe ketqua_qlm.csv

- `test`: kiểm thử tự động, **phải in 0 lỗi**. `demo`: ví dụ n = 5 (a = 2, 3, 5, 7, 8; S = 10, đáp án 3).
- `sinh_test.exe tests`: sinh lại bộ test, trùng với `tests/` đã kèm (chỉ cần khi muốn tạo lại).
- `bench`: đo đầy đủ, ghi CSV. Chạy khoảng vài phút đến ~10 phút (n = 38..40 lâu nhất); không dùng máy lúc đó.
- `ve_do_thi.exe`: tổng hợp và vẽ SVG (mở bằng trình duyệt; Word 365 chèn được SVG). In `0 lan SAI` nếu CSV sạch.
- Chạy thử nhanh: `qlm.exe chay tests/A_R_n30_s1.txt` (hai giải thuật trên một tệp), hoặc `chay tests/danh_sach.txt` cho toàn bộ.
- Hoặc một lệnh (tùy chọn): `g++ -O2 -std=c++17 -o chay_tat_ca.exe chay_tat_ca.cpp` rồi `chay_tat_ca.exe [n_toi_da]`. Chương trình này tự sinh `tests_qlm/`, đo và vẽ vào thư mục `ket_qua/`, và đòi ba chương trình ở trên có tên đúng `qlm.exe`, `sinh_test.exe`, `ve_do_thi.exe` nằm cùng thư mục.
- Luôn có `-O2`; đóng các chương trình nặng, cắm sạc, chọn hiệu năng cao khi đo.

## 6. Các cột của `ketqua_qlm.csv`

| Cột | Ý nghĩa |
| --- | --- |
| `serie`, `loai`, `muc`, `tep` | nhóm test, loại dữ liệu (R/W), mức, tên tệp |
| `n`, `S`, `tong` | kích thước, tổng mục tiêu, tổng toàn dãy |
| `lan` | lần đo thứ mấy |
| `thuat_toan` | `quay_lui`, `mitm` hoặc `qhd` (Quy hoạch động, chỉ Serie A) |
| `dap_an` | số tập con có tổng S |
| `nut`, `so_sanh` | Quay lui: số nút và số phép so sánh |
| `ops`, `list_a`, `list_b` | MITM: số phép cơ bản, kích thước hai danh sách; QHD: số phép cập nhật dp |
| `ms` | thời gian (ms) |
| `dung` | 1 nếu đáp án khớp mọi cách kiểm tra |

**Định nghĩa phép toán.** Quay lui: phép so sánh (tối đa 3 mỗi nút). MITM: phép dịch con trỏ và trộn, tối đa 3(2^h + 2^(n−h)) − 4. QHD: phép cập nhật Σ(S − aᵢ + 1). Ba loại phép này khác bản chất, chỉ nên so sánh xu hướng tăng theo n, không so giá trị tuyệt đối.

## 7. Kiểm tra tính đúng

`qlm.exe test` chạy 15 836 phép kiểm tra tự động, gồm ba lớp: (1) các test nhỏ có đáp án biết trước; (2) dữ liệu ngẫu nhiên với n ≤ 20, đối chiếu với vét cạn bitmask; (3) dữ liệu ngẫu nhiên với n ≤ 30 và S nhỏ, đối chiếu với Quy hoạch động. Khi `bench`, đáp án của cả ba giải thuật phải trùng nhau trên mọi tệp, nếu không chương trình dừng và báo lỗi. `ve_do_thi.exe` in số lần đo SAI và kiểm tra ops của MITM không vượt cận lý thuyết.

## 8. Lưu ý khi dùng số liệu trong báo cáo

- Chỉ so sánh ba giải thuật bằng số liệu từ **cùng một lần chạy `bench`** trên cùng bộ `tests/` này, cùng một máy.
- Phần đo riêng Quy hoạch động (`README_quy_hoach_dong.md`) dùng bộ test khác, **không trộn** với Bảng và Hình của bộ này.
- Với Quay lui, số nút và số phép so sánh là số tất định dùng để kiểm chứng; thời gian đổi theo máy.
