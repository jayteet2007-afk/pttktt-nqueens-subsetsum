# Bài toán N quân hậu: Vét cạn, Quay lui và Las Vegas (Đề 15)

Bộ thử nghiệm và đo hiệu năng cho bài toán **N quân hậu** (đếm tất cả nghiệm và tìm 1 nghiệm hợp lệ) gồm ba chiến lược chính: **Vét cạn (hoán vị)**, **Quay lui** (bản mảng đánh dấu và bản Bitmask 64-bit) và **Las Vegas** (bản thuần và bản lai). Dữ liệu thử nghiệm là **các tệp có sẵn** trong `tests/` do `tao_du_lieu.cpp` sinh ra, không nhập tay.

## 1. Bài toán

Cho bàn cờ kích thước $n \times n$. Hãy đặt $n$ quân hậu sao cho không có hai quân nào tấn công nhau (khác hàng, khác cột, khác đường chéo chính và đường chéo phụ). Bộ thử nghiệm phục vụ hai tác vụ:

- **Đếm tất cả nghiệm $Q(n)$:** đối chiếu với dãy số chuẩn OEIS A000170.
  - **Vét cạn (hoán vị):** duyệt toàn bộ $n!$ hoán vị và kiểm tra cặp hậu; số phép kiểm tra lý thuyết $n!\cdot C(n, 2)$, số nút cây trạng thái $\sum_k n!/(n-k)!$.
  - **Quay lui mảng đánh dấu:** đặt hậu theo từng dòng, dùng mảng đánh dấu cột/đường chéo để cắt tỉa sớm.
  - **Quay lui Bitmask 64-bit:** nén trạng thái cột và hai đường chéo vào các biến bit 64-bit để tối ưu tốc độ.
- **Tìm 1 nghiệm hợp lệ:**
  - **Quay lui dừng sớm** (mảng đánh dấu và bitmask 64-bit).
  - **Las Vegas thuần:** đặt hậu ngẫu nhiên từng dòng, gặp ngõ cụt thì khởi động lại (restart).
  - **Las Vegas lai ($k = \lceil 0{,}85n \rceil$):** đặt ngẫu nhiên $k$ dòng đầu (Pha 1), sau đó hoàn tất bằng quay lui (Pha 2).

*(Hai biến thể phụ gồm Bitmask đối xứng và Las Vegas lai tối ưu mặc định được tắt qua cờ `CHAY_THEM_BIEN_THE=false`, vì báo cáo chỉ tập trung vào 3 chiến lược chính và biến thể Las Vegas lai tối ưu ở $n = 1000$ có thể chạy rất lâu hoặc không dừng.)*

## 2. Cấu trúc thư mục

```text
n_quan_hau/
├── tao_du_lieu.cpp              sinh thư mục tests/ (19 tệp)
├── chay_thuc_nghiem.cpp         các giải thuật, kiểm chứng kết quả và đo thời gian (C++)
├── ve_hinh_cau_hinh.py          đọc CSV, xuất Hình 2.4, Hình 2.7 và bảng xác suất p̂ (Python)
├── tao_bang_tong_hop.py         đọc CSV, xuất bảng tổng hợp Excel 4 sheet (Python)
├── README_nquanhau.md           tệp này
├── tests/                       19 tệp test kích thước bàn cờ n
└── (sau khi chạy)
    ├── ketqua_thuc_nghiem.csv
    ├── hinh_2_4_vet_can.png
    ├── hinh_2_7_las_vegas_xac_suat.png
    ├── bang_las_vegas_p_hat.csv
    └── bang_tong_hop_bao_cao.xlsx
```

## 3. Môi trường

- Máy đo chuẩn: **AMD Ryzen 7 6800H, RAM 16 GB DDR5, Windows 11**.
- Trình biên dịch C++: `g++` (MSYS2) 16.2.0, cờ biên dịch `-O2 -std=c++17 -Wall -Wextra`.
- Môi trường Python (dùng để vẽ đồ thị và xuất bảng tổng hợp): cài đặt `matplotlib`, `numpy`, `pandas`, `openpyxl`.
- Số nút, số phép toán và số nghiệm $Q(n)$ **không phụ thuộc máy**; thời gian thực thi (ms) và số lần thử ngẫu nhiên của Las Vegas phải đo lại đồng bộ trên cùng một máy.

## 4. Dữ liệu thử nghiệm (`tests/`)

Thư mục `tests/` gồm **19 tệp test** do `tao_du_lieu.exe` sinh ra để phục vụ cả hai nhóm thí nghiệm:

| Nhóm thí nghiệm | Dải kích thước $n$ | Ghi chú |
| --- | --- | --- |
| Đếm tất cả nghiệm $Q(n)$ | $n = 5 \dots 14$ | Vét cạn đo ở $n = 5 \dots 11$; Quay lui mảng và Bitmask đo tới $n = 14$. |
| Tìm 1 nghiệm hợp lệ | $n = 8, 12, 16, 20, 30, 50, 100, 200, 1000$ | Quay lui dừng sớm chạy tới $n = 30$; Las Vegas thuần tới $n = 200$; Las Vegas lai tới $n = 1000$. |

## 5. Cách chạy (Windows, cmd hoặc PowerShell)

Gõ từng lệnh, đợi xong rồi mới gõ lệnh tiếp theo.

### Bước 1: Biên dịch chương trình C++

```powershell
g++ -O2 -std=c++17 -Wall -Wextra tao_du_lieu.cpp -o tao_du_lieu.exe
g++ -O2 -std=c++17 -Wall -Wextra chay_thuc_nghiem.cpp -o chay_thuc_nghiem.exe
```

### Bước 2: Sinh dữ liệu test

```powershell
tao_du_lieu.exe
```

Lệnh này tạo thư mục `tests/` gồm 19 tệp.

### Bước 3: Chạy thực nghiệm và đo thời gian

```powershell
chay_thuc_nghiem.exe
```

- Quá trình chạy mất khoảng **5–10 phút**; **không sử dụng máy** trong lúc đo để tránh nhiễu thời gian.
- Khi kết thúc, màn hình phải in dòng: `So dong KIEM CHUNG = SAI: 0`.
- Kết quả ghi ra tệp `ketqua_thuc_nghiem.csv`.

### Bước 4: Vẽ hình và xuất bảng xác suất $\hat{p}$

Cài đặt thư viện (chỉ cần chạy 1 lần):

```powershell
pip install matplotlib numpy pandas
```

Chạy script vẽ hình:

```powershell
python ve_hinh_cau_hinh.py
```

- Đầu ra: `hinh_2_4_vet_can.png`, `hinh_2_7_las_vegas_xac_suat.png`, và `bang_las_vegas_p_hat.csv`.
- Chân hình mặc định ghi `AMD Ryzen 7 6800H | RAM 16 GB DDR5` (có thể chỉnh `CPU_MAC_DINH` / `RAM_MAC_DINH` ở đầu file, hoặc truyền tham số dòng lệnh):

```powershell
python ve_hinh_cau_hinh.py --cpu "AMD Ryzen 7 6800H" --ram "16 GB DDR5" --cc "g++ 13.2.0"
```

- Nên để script tự lấy phiên bản `g++` trên máy của bạn. Script đồng thời in hệ số $c$, $R^2$ và sai lệch `ops`/`nodes` so với lý thuyết (yêu cầu **0%**).

### Bước 5: Xuất bảng tổng hợp Excel

Cài đặt thư viện (chỉ cần chạy 1 lần):

```powershell
pip install openpyxl
```

Chạy script tạo bảng:

```powershell
python tao_bang_tong_hop.py
```

- Đầu ra: `bang_tong_hop_bao_cao.xlsx` gồm **4 sheet**: đếm nghiệm chi tiết, speedup (hệ số tăng tốc), tìm 1 nghiệm chi tiết, và so sánh thời gian.
- Nếu vẫn dùng `ve_do_thi_so_sanh.py`, script này đọc trực tiếp `ketqua_thuc_nghiem.csv` (tên tệp đã khớp sẵn).

### Bước 6: Cập nhật vào báo cáo Word

- Thay 2 hình trong báo cáo (Hình 2.4 và Hình 2.7); cập nhật lại $c$ và $R^2$ trong chú thích nếu báo cáo có nêu.
- Cập nhật đồng bộ lại các bảng số liệu (Bảng 2.4/2.5/2.6 hoặc các bảng Chương 3 tương ứng) và con số trong văn bản từ `ketqua_thuc_nghiem.csv` **mới** để mọi bảng/hình cùng đến từ một máy. Số lần thử Las Vegas sẽ khác so với bản cũ.

## 6. Cơ chế đo đạc và định nghĩa phép toán

- **Đo thời gian chính xác:** mỗi phép đo được lặp lại cho đủ $\ge 2\text{ ms}$ rồi chia trung bình (tránh nhiễu ở $n$ nhỏ khi thời gian chạy đơn lẻ chỉ khoảng $0{,}01\text{ ms}$, sát độ phân giải đồng hồ).
- **Tách riêng đếm và đo giờ:** hàm đếm (`<true>`) và hàm đo thời gian (`<false>`) được biên dịch/tách riêng để chi phí tăng biến đếm không làm chậm thời gian đo thực tế.
- **Định nghĩa phép toán (`ops`):**
  - **Vét cạn:** đếm chính xác $n!\cdot C(n, 2)$ phép kiểm tra cặp hậu.
  - **Quay lui mảng đánh dấu:** đếm $n$ phép trên mỗi nút.
  - **Quay lui Bitmask:** đếm số lần đặt hậu.
  - *Lưu ý:* hai cột `ops` của quay lui mảng và bitmask khác bản chất nên **không so sánh trực tiếp** với nhau, cần nêu rõ trong báo cáo.

## 7. Kiểm tra tính đúng

- Toàn bộ kết quả đếm của bản đếm (`<true>`) và bản đo giờ (`<false>`) đều được kiểm tra chéo với dãy OEIS A000170.
- Các nghiệm của Las Vegas và Quay lui tìm 1 nghiệm đều được xác thực qua hàm `kiemTraNghiemHopLe`.
- Cuối quá trình `chay_thuc_nghiem.exe`, chương trình tổng kết số dòng sai (`So dong KIEM CHUNG = SAI: 0`).
- Script `ve_hinh_cau_hinh.py` in kiểm chứng sai lệch `ops`/`nodes` của Vét cạn so với công thức lý thuyết (phải đạt **0%**).

## 8. Những cải tiến so với bản cũ & lưu ý khi dùng số liệu

### Đã sửa so với bản cũ

1. **Đo thời gian:** lặp phép đo cho đủ $\ge 2\text{ ms}$ rồi lấy trung bình để khử nhiễu ở $n$ nhỏ.
2. **Tách đếm (`<true>`) và đo giờ (`<false>`):** kiểm tra kết quả cả hai bản; bổ sung `kiemTraNghiemHopLe` và tổng kết số dòng `SAI`.
3. **Tắt hai biến thể phụ mặc định** (`CHAY_THEM_BIEN_THE=false`) để bám sát 3 chiến lược của báo cáo và tránh treo ở $n = 1000$.
4. **Chuẩn hóa tên tệp đầu ra** thành `ketqua_thuc_nghiem.csv` (bản cũ ghi `ketqua_thuc_nghiem_hoan_thien.csv` và thiếu cột `bo_nho_bytes`).
5. **Sửa thông báo lỗi** nhắc nhầm tên `tao_du_lieu_2.cpp` thành `tao_du_lieu.cpp`.

### Phần giữ nguyên (đã đúng)

- Công thức Vét cạn $n!\cdot C(n, 2)$ và số nút cây trạng thái.
- Logic Quay lui mảng, Bitmask và dãy đối chiếu OEIS A000170.
- Danh sách kích thước $n = 8, 12, 16, 20, 30, 50, 100, 200, 1000$.

### Lưu ý khi đưa vào báo cáo

- Luôn biên dịch với `-O2`, đóng các chương trình nặng, cắm sạc và chọn chế độ hiệu năng cao khi đo.
- Chỉ dùng số liệu từ **cùng một lần chạy** trên cùng một máy cho tất cả bảng và hình.
- Nêu rõ sự khác biệt trong định nghĩa `ops` giữa Quay lui mảng và Bitmask khi phân tích so sánh.
4. Ghi ra đúng tên ketqua_thuc_nghiem.csv (bản cũ ghi ketqua_thuc_nghiem_hoan_thien.csv nhưng CSV bạn gửi tên khác và thiếu cột bo_nho_bytes -> là bản chạy cũ).
5. Sửa thông báo lỗi nhắc nhầm tên tao_du_lieu_2.cpp.
KHÔNG CẦN SỬA (đã đúng): công thức vét cạn n!*C(n,2) và số nút; quay lui; bitmask; OEIS A000170; danh sách n = 8,12,16,20,30,50,100,200,1000.
LƯU Ý BÁO CÁO: ops của quay lui mảng đếm n phép/nút, ops của bitmask đếm số lần đặt hậu -> hai cột không so sánh trực tiếp được, phải nêu rõ.
