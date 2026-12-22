# -*- coding: utf-8 -*-
"""Vẽ 2 hình SO SÁNH CHUNG (mỗi bài toán 1 hình, đủ giải thuật, thang log) từ dữ liệu thô.
  - n quân hậu : đọc ketqua_thuc_nghiem.csv   -> hinh_so_sanh_chung_n_quan_hau.png
  - Tổng tập con: đọc ketqua_qlm.csv          -> hinh_so_sanh_chung_tong_tap_con.png
Chạy:  python ve_so_sanh_chung.py
   (hoặc: python ve_so_sanh_chung.py --nq ketqua_thuc_nghiem.csv --sub ketqua_qlm.csv --out .)
Cần: pip install matplotlib numpy pandas
"""
import argparse, os, subprocess, sys
import pandas as pd
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

CPU_MAC_DINH = "AMD Ryzen 7 6800H"
RAM_MAC_DINH = "16 GB DDR5"

ap = argparse.ArgumentParser()
ap.add_argument("--nq", default="ketqua_thuc_nghiem.csv")
ap.add_argument("--sub", default="ketqua_qlm.csv")
ap.add_argument("--out", default=".")
ap.add_argument("--cpu", default=CPU_MAC_DINH)
ap.add_argument("--ram", default=RAM_MAC_DINH)
a = ap.parse_args()
try:
    cc = "g++ " + subprocess.check_output(["g++", "--version"], text=True).splitlines()[0].split()[-1]
except Exception:
    cc = "g++"
footer = f"CPU: {a.cpu} | RAM: {a.ram} | Windows 11 | {cc} | -O2 -std=c++17 -Wall -Wextra"
plt.rcParams.update({"font.size": 10, "axes.grid": True, "grid.alpha": 0.3,
                     "axes.spines.top": False, "axes.spines.right": False})

def duong(ax, d, cot, nhan, mau, mk, err=False, thieu_ok=True):
    g = d.groupby("n")[cot].agg(["mean", "std"]).dropna(subset=["mean"]).reset_index()
    g = g[g["mean"] > 0]
    if g.empty: return
    yerr = None
    if err:   # cắt cận dưới để thanh sai số không tụt xuống <= 0 trên thang log
        sd = g["std"].fillna(0)
        yerr = [(sd.clip(upper=g["mean"] * 0.9)).values, sd.values]
    ax.errorbar(g.n, g["mean"], yerr=yerr, marker=mk, color=mau,
                lw=1.6, ms=5, capsize=2.5, label=nhan)

def hoan_thien(ax, tieu_de, ylab, xlab="n"):
    ax.set_yscale("log"); ax.set_title(tieu_de, fontsize=10.5); ax.set_ylabel(ylab); ax.set_xlabel(xlab)
    ax.legend(fontsize=8)

# ===================== n QUÂN HẬU =====================
df = pd.read_csv(a.nq)
if (df.kiem_chung != "DUNG").any(): sys.exit("CSV n quân hậu có dòng kiem_chung != DUNG.")
cnt, fnd = df[df.che_do == "COUNT"], df[df.che_do == "FIND_ONE"]
M = {"VetCan": ("Vét cạn", "#7570b3", "^"), "QuayLuiMang": ("Quay lui (mảng đánh dấu)", "#d95f02", "o"),
     "QuayLuiBitmask": ("Quay lui (bitmask)", "#1b9e77", "s"),
     "QuayLuiMang_1N": ("Quay lui mảng (1 nghiệm)", "#d95f02", "o"),
     "QuayLuiBitmask_1N": ("Quay lui bitmask (1 nghiệm)", "#1b9e77", "s"),
     "LasVegasThuan": ("Las Vegas thuần", "#e7298a", "v"), "LasVegasLai": ("Las Vegas lai", "#666666", "D")}
fig, ax = plt.subplots(2, 2, figsize=(13, 9))
for k in ("VetCan", "QuayLuiMang", "QuayLuiBitmask"):
    d = cnt[cnt.giai_thuat == k]; l, c, m = M[k]
    duong(ax[0, 0], d, "thoi_gian_ms", l, c, m, err=True); duong(ax[1, 0], d, "ops", l, c, m)
for k in ("QuayLuiMang_1N", "QuayLuiBitmask_1N", "LasVegasThuan", "LasVegasLai"):
    d = fnd[fnd.giai_thuat == k]; l, c, m = M[k]
    duong(ax[0, 1], d, "thoi_gian_ms", l, c, m, err=True); duong(ax[1, 1], d, "ops", l, c, m)
hoan_thien(ax[0, 0], "(a) Đếm tất cả nghiệm - thời gian", "Thời gian (ms)")
hoan_thien(ax[1, 0], "(c) Đếm tất cả nghiệm - số phép toán", "Số phép toán cơ bản")
hoan_thien(ax[0, 1], "(b) Tìm 1 nghiệm - thời gian", "Thời gian (ms)")
hoan_thien(ax[1, 1], "(d) Tìm 1 nghiệm - số phép toán", "Số phép toán cơ bản")
for x in (ax[0, 1], ax[1, 1]): x.set_xscale("log")
fig.suptitle("n quân hậu: so sánh chung các giải thuật (trung bình ± độ lệch chuẩn, thang log)", fontsize=13)
fig.text(0.5, 0.005, footer + "   |   Lưu ý: 'phép toán' của quay lui mảng đếm n phép/nút, của bitmask đếm số lần đặt hậu.",
         ha="center", fontsize=7.5, color="gray")
fig.tight_layout(rect=(0, 0.02, 1, 0.96))
p1 = os.path.join(a.out, "hinh_so_sanh_chung_n_quan_hau.png"); fig.savefig(p1, dpi=200); plt.close(fig)

# ===================== TỔNG TẬP CON =====================
s = pd.read_csv(a.sub)
s = s[s.serie == "A"].copy()
if (s.dung != 1).any(): sys.exit("CSV tổng tập con có dòng dung != 1.")
s["ops_chung"] = s.ops.fillna(s.so_sanh)   # quay lui: số phép so sánh; MITM/QHD: ops
T = {"quay_lui": ("Quay lui cắt nhánh", "#d95f02", "o"), "mitm": ("Meet-in-the-middle", "#1b9e77", "s"),
     "qhd": ("Quy hoạch động", "#7570b3", "^")}
if "qhd" not in set(s.thuat_toan): print("[CANH BAO] CSV chưa có dòng qhd: hãy dùng quay_lui_mitm.cpp mới rồi chạy lại bench.")
fig, ax = plt.subplots(2, 2, figsize=(13, 9))
for j, (loai, ten) in enumerate((("R", "dữ liệu ngẫu nhiên"), ("W", "dữ liệu xấu nhất (S không đạt được)"))):
    for k, (l, c, m) in T.items():
        d = s[(s.loai == loai) & (s.thuat_toan == k)]
        duong(ax[0, j], d, "ms", l, c, m, err=True); duong(ax[1, j], d, "ops_chung", l, c, m)
    hoan_thien(ax[0, j], f"({'ab'[j]}) Thời gian - {ten}", "Thời gian (ms)")
    hoan_thien(ax[1, j], f"({'cd'[j]}) Số phép toán - {ten}", "Số phép toán cơ bản")
fig.suptitle("Tổng tập con: so sánh chung 3 giải thuật (trung bình ± độ lệch chuẩn, thang log)", fontsize=13)
fig.text(0.5, 0.005, footer + "   |   'phép toán': quay lui = phép so sánh; MITM = phép dịch con trỏ/trộn; QHD = phép cập nhật dp.",
         ha="center", fontsize=7.5, color="gray")
fig.tight_layout(rect=(0, 0.02, 1, 0.96))
p2 = os.path.join(a.out, "hinh_so_sanh_chung_tong_tap_con.png"); fig.savefig(p2, dpi=200); plt.close(fig)
print("Đã tạo:", p1, p2)
