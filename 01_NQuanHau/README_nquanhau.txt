CHẠY LẠI BỘ THỬ NGHIỆM N QUÂN HẬU TRÊN MÁY CỦA BẠN (Windows + MinGW g++)

Chuẩn bị: cắm sạc, chọn High performance, đóng trình duyệt/game/IDE, tắt antivirus quét nền.
Để 3 file (tao_du_lieu.cpp, chay_thuc_nghiem.cpp, ve_hinh_cau_hinh.py) trong 1 thư mục trống.

B1. Mở cmd/PowerShell tại thư mục đó rồi gõ:
    g++ -O2 -std=c++17 -Wall -Wextra tao_du_lieu.cpp -o tao_du_lieu.exe
    g++ -O2 -std=c++17 -Wall -Wextra chay_thuc_nghiem.cpp -o chay_thuc_nghiem.exe
B2. tao_du_lieu.exe            (tạo thư mục tests/, 19 file)
B3. chay_thuc_nghiem.exe       (mất khoảng 5-10 phút, KHÔNG dùng máy lúc chạy;
                                cuối cùng phải in "So dong KIEM CHUNG = SAI: 0")
B4. pip install matplotlib numpy pandas   (1 lần)
    python ve_hinh_cau_hinh.py
    -> hinh_2_4_vet_can.png, hinh_2_7_las_vegas_xac_suat.png, bang_las_vegas_p_hat.csv
    Chân hình mặc định ghi: AMD Ryzen 7 6800H | RAM 16 GB DDR5 (sửa CPU_MAC_DINH/RAM_MAC_DINH đầu file, hoặc dùng --cpu "AMD Ryzen 7 6800H" --ram "16 GB DDR5" --cc "g++ 13.2.0").
    Nên để script tự lấy phiên bản g++ của máy bạn.
    Script cũng in c, R^2 và sai lệch ops/nodes so với lý thuyết (phải 0%).
B4b. pip install openpyxl     (1 lần)
    python tao_bang_tong_hop.py
    -> bang_tong_hop_bao_cao.xlsx (4 sheet: đếm nghiệm chi tiết, speedup, tìm 1 nghiệm chi tiết, so sánh thời gian)
B5. Thay 2 hình trong Word (Hình 2.4 và 2.7); cập nhật c và R^2 trong chú thích nếu báo cáo có nêu.
    Đồng thời cập nhật lại Bảng 2.4/2.5/2.6 và các con số trong văn bản từ ketqua_thuc_nghiem.csv MỚI,
    để mọi bảng/hình cùng 1 máy. Số lần thử Las Vegas sẽ khác bản cũ (xem ghi chú sửa lỗi).
Nếu ve_do_thi_so_sanh.py của bạn vẫn dùng: nó đọc ketqua_thuc_nghiem.csv (tên file đã khớp).

ĐÃ SỬA SO VỚI BẢN CỦA BẠN
1. Đo thời gian: mỗi phép đo lặp lại cho đủ >= 2 ms rồi chia trung bình (n nhỏ trước đây chỉ ~0,01 ms, sát độ phân giải đồng hồ nên nhiễu).
2. Đếm (bản <true>) và đo giờ (bản <false>) tách riêng; kiểm tra kết quả cả hai bản; Las Vegas/quay lui 1 nghiệm kiểm tra bằng kiemTraNghiemHopLe và có tổng kết số dòng SAI.
3. Hai biến thể phụ (Bitmask đối xứng, Las Vegas lai tối ưu) mặc định TẮT (CHAY_THEM_BIEN_THE=false):
   báo cáo chỉ có 3 chiến lược; và Las Vegas lai tối ưu ở n=1000 có thể chạy rất lâu/không dừng.
4. Ghi ra đúng tên ketqua_thuc_nghiem.csv (bản cũ ghi ketqua_thuc_nghiem_hoan_thien.csv nhưng CSV bạn gửi tên khác và thiếu cột bo_nho_bytes -> là bản chạy cũ).
5. Sửa thông báo lỗi nhắc nhầm tên tao_du_lieu_2.cpp.
KHÔNG CẦN SỬA (đã đúng): công thức vét cạn n!*C(n,2) và số nút; quay lui; bitmask; OEIS A000170; danh sách n = 8,12,16,20,30,50,100,200,1000.
LƯU Ý BÁO CÁO: ops của quay lui mảng đếm n phép/nút, ops của bitmask đếm số lần đặt hậu -> hai cột không so sánh trực tiếp được, phải nêu rõ.
