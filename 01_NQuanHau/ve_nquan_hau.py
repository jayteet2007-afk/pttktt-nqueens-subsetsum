# -*- coding: utf-8 -*-
"""Vẽ lại 2 hình (Hình 2.4 vét cạn, Hình 2.7 Las Vegas) từ ketqua_thuc_nghiem.csv của CHÍNH máy bạn.
Chạy:  python ve_hinh_cau_hinh.py  [--csv ketqua_thuc_nghiem.csv] [--cpu "Tên CPU"] [--cc "g++ 13.2.0"]
Cần: pip install matplotlib numpy pandas
"""
import argparse, math, os, platform, subprocess, sys
import numpy as np, pandas as pd
import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt

# ===== CẤU HÌNH MÁY CỦA BẠN (sửa tại đây nếu tên CPU chính xác hơn, vd "AMD Ryzen 5 6700") =====
CPU_MAC_DINH = "AMD Ryzen 7 6800H"
RAM_MAC_DINH = "16 GB DDR5"
# ==========================================================================================

def lay_cpu():
    try:
        if platform.system() == "Windows":
            out = subprocess.check_output(
                ["powershell", "-NoProfile", "-Command",
                 "(Get-CimInstance Win32_Processor).Name"], text=True, timeout=20).strip()
            if out: return " ".join(out.split())
        elif platform.system() == "Linux":
            for l in open("/proc/cpuinfo"):
                if l.startswith("model name"): return " ".join(l.split(":", 1)[1].split())
    except Exception:
        pass
    return os.environ.get("PROCESSOR_IDENTIFIER", platform.processor() or "CPU không rõ")

def lay_cc():
    try:
        o = subprocess.check_output(["g++", "--version"], text=True, timeout=20).splitlines()[0]
        return "g++ " + o.split()[-1]
    except Exception:
        return "g++"

ap = argparse.ArgumentParser()
ap.add_argument("--csv", default="ketqua_thuc_nghiem.csv")
ap.add_argument("--cpu", default=None)
ap.add_argument("--cc", default=None)
ap.add_argument("--ram", default=RAM_MAC_DINH)
ap.add_argument("--out", default=".")
a = ap.parse_args()
cpu = a.cpu or CPU_MAC_DINH  # muốn tự dò CPU: đổi thành lay_cpu()
cc = a.cc or lay_cc()
footer = f"CPU: {cpu} | RAM: {a.ram} | Windows 11 | {cc} | -O2 -std=c++17 -Wall -Wextra"
print("Footer:", footer)

df = pd.read_csv(a.csv)
if (df["kiem_chung"] != "DUNG").any():
    sys.exit("CSV có dòng kiem_chung != DUNG, không vẽ.")
plt.rcParams.update({"font.size": 10, "axes.grid": True, "grid.alpha": 0.3,
                     "axes.spines.top": False, "axes.spines.right": False})
CAM = "#d95f02"

# ---------------- Hình 2.4: vét cạn ----------------
v = df[df.giai_thuat == "VetCan"]
g = v.groupby("n").agg(t=("thoi_gian_ms", "mean"), sd=("thoi_gian_ms", "std"),
                       ops=("ops", "mean"), nodes=("nodes", "mean")).reset_index()
ns = g.n.values.astype(int)
fact = np.array([math.factorial(n) for n in ns], float)
ops_ly = fact * ns * (ns - 1) / 2
nodes_ly = np.array([sum(math.factorial(n) // math.factorial(n - k) for k in range(n + 1)) for n in ns], float)
sai_ops = np.abs(g.ops.values / ops_ly - 1).max() * 100
sai_nodes = np.abs(g.nodes.values / nodes_ly - 1).max() * 100
print(f"Sai lệch ops so với lý thuyết: {sai_ops:.4f}%  | nodes: {sai_nodes:.4f}%")

# khớp c trong t = c * n! * n^2 trên các điểm >= 0,01 ms (log-space)
f = fact * ns ** 2
ok = g.t.values >= 0.01
c = math.exp(np.mean(np.log(g.t.values[ok] / f[ok])))
pred = np.log(g.t.values[ok]); fit = np.log(c * f[ok])
r2 = 1 - np.sum((pred - fit) ** 2) / np.sum((pred - pred.mean()) ** 2)
print(f"c = {c:.3e}, R^2 (log) = {r2:.4f}")

fig, ax = plt.subplots(1, 3, figsize=(16, 4.9))
nn = np.linspace(ns.min(), ns.max(), 200)
fi = np.array([math.gamma(x + 1) for x in nn])
ax[0].plot(nn, c * fi * nn ** 2, "k-", lw=1.8, label=f"lý thuyết $c\\cdot n!\\cdot n^2$ (c={c:.2e}, R²={r2:.2f})")
ax[0].errorbar(ns[ok], g.t[ok], yerr=g.sd[ok].fillna(0), fmt="o", color=CAM, capsize=3, label="thực nghiệm (TB ± độ lệch chuẩn)")
if (~ok).any():
    ax[0].plot(ns[~ok], g.t[~ok], "o", mfc="none", color=CAM, label="thực nghiệm, dưới 0.01 ms (nhiễu)")
ax[0].set_ylabel("Thời gian chạy (ms), thang log")
ax[1].plot(ns, ops_ly, "k-", lw=1.8, label="lý thuyết chính xác $n!\\cdot n(n-1)/2$")
ax[1].plot(ns, g.ops, "o", color=CAM, label="thực nghiệm (trung bình)")
ax[1].set_ylabel("Số phép toán cơ bản, thang log")
ax[2].plot(ns, nodes_ly, "k-", lw=1.8, label="lý thuyết chính xác $\\sum_k n!/(n-k)!$")
ax[2].plot(ns, g.nodes, "o", color=CAM, label="thực nghiệm (trung bình)")
ax[2].set_ylabel("Số nút của cây trạng thái, thang log")
for x in ax:
    x.set_yscale("log"); x.set_xlabel("Kích thước bàn cờ n"); x.set_xticks(ns); x.legend(fontsize=8, loc="upper left")
n_runs = int(v.groupby("n").size().iloc[0])
fig.suptitle(f"Vét cạn: độ phức tạp thực nghiệm theo n  (mỗi mức {n_runs} lần chạy)", fontsize=13)
fig.text(0.5, 0.01, footer, ha="center", fontsize=8, color="gray")
fig.tight_layout(rect=(0, 0.04, 1, 0.95))
p1 = os.path.join(a.out, "hinh_2_4_vet_can.png"); fig.savefig(p1, dpi=200); plt.close(fig)

# ---------------- Hình 2.7: Las Vegas ----------------
fig, x = plt.subplots(figsize=(8.5, 5.6))
tab = []
for ten, nhan, mau, mk in (("LasVegasThuan", "Las Vegas thuần", "#1b9e77", "s"),
                           ("LasVegasLai", "Las Vegas lai (k=⌈0,85n⌉)", CAM, "o")):
    d = df[df.giai_thuat == ten].copy()
    d["lan_thu"] = d.restarts + 1
    h = d.groupby("n").lan_thu.mean()
    p = 1.0 / h
    x.plot(p.index, p.values, marker=mk, color=mau, label=nhan)
    for n_, v_ in zip(h.index, h.values): tab.append((ten, n_, round(v_, 2), round(1 / v_, 6)))
x.set_xscale("log"); x.set_yscale("log")
x.set_xlabel("Kích thước bàn cờ n"); x.set_ylabel("Xác suất ước lượng p̂ = 1 / (số lần thử trung bình)")
x.set_title("Xác suất ước lượng một lần thử thành công của Las Vegas\n(lý thuyết: số lần thử có kỳ vọng E[T]=1/p, phân phối hình học)", fontsize=10)
x.legend()
fig.text(0.5, 0.005, footer, ha="center", fontsize=7.5, color="gray")
fig.tight_layout(rect=(0, 0.03, 1, 1))
p2 = os.path.join(a.out, "hinh_2_7_las_vegas_xac_suat.png"); fig.savefig(p2, dpi=200); plt.close(fig)
pd.DataFrame(tab, columns=["giai_thuat", "n", "so_lan_thu_TB", "p_hat"]).to_csv(
    os.path.join(a.out, "bang_las_vegas_p_hat.csv"), index=False)
print("Đã tạo:", p1, p2)
