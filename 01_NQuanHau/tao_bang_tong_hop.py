# -*- coding: utf-8 -*-
"""Tạo bang_tong_hop_bao_cao.xlsx (4 sheet) từ ketqua_thuc_nghiem.csv.
Chạy:  python tao_bang_tong_hop.py [--csv ketqua_thuc_nghiem.csv] [--out bang_tong_hop_bao_cao.xlsx]
Cần:   pip install pandas openpyxl
"""
import argparse, sys
import pandas as pd
from openpyxl.styles import Font, PatternFill, Alignment
from openpyxl.utils import get_column_letter

ap = argparse.ArgumentParser()
ap.add_argument("--csv", default="ketqua_thuc_nghiem.csv")
ap.add_argument("--out", default="bang_tong_hop_bao_cao.xlsx")
a = ap.parse_args()
df = pd.read_csv(a.csv)

def kc(s):  # "5/5 DUNG"
    return f"{(s == 'DUNG').sum()}/{len(s)} " + ("DUNG" if (s == "DUNG").all() else "CO_SAI")

def tom_tat(d, find):
    rows = []
    for (n, gt), g in d.groupby(["n", "giai_thuat"], sort=False):
        t = g.thoi_gian_ms
        r = {"n": n, "giai_thuat": gt, "so_luot": len(g)}
        if not find:
            r["so_nghiem"] = g.ket_qua.iloc[0]
        r["kiem_chung"] = kc(g.kiem_chung)
        if find:
            r.update(nodes_mean=g.nodes.mean(), nodes_std=g.nodes.std(ddof=1), ops_mean=g.ops.mean(),
                     restarts_mean=g.restarts.mean(), restarts_max=g.restarts.max())
        else:
            r.update(nodes=g.nodes.iloc[0], ops=g.ops.iloc[0])
        r.update(time_mean_ms=t.mean(), time_std_ms=t.std(ddof=1), time_min_ms=t.min(),
                 time_max_ms=t.max(), ns_per_op=g.ns_per_op.mean())
        rows.append(r)
    return pd.DataFrame(rows).sort_values(["n"], kind="stable").reset_index(drop=True)

dem = tom_tat(df[df.che_do == "COUNT"], False)
tim = tom_tat(df[df.che_do == "FIND_ONE"], True)
if (df.kiem_chung != "DUNG").any():
    print("[CANH BAO] CSV có dòng kiem_chung != DUNG")

# Sheet 2: speedup
p = dem.pivot(index="n", columns="giai_thuat", values="time_mean_ms")
nd = dem.pivot(index="n", columns="giai_thuat", values="nodes")
sn = dem.groupby("n").so_nghiem.first()
sp = pd.DataFrame({"n": p.index, "So_nghiem": sn.values,
                   "Nodes_VetCan": nd.get("VetCan").values, "Nodes_QuayLui": nd["QuayLuiMang"].values})
sp["Giam_Nodes_VC_vs_QL (lan)"] = sp.Nodes_VetCan / sp.Nodes_QuayLui
sp["Time_VetCan_ms"] = p.get("VetCan").values
sp["Time_QLMang_ms"] = p["QuayLuiMang"].values
sp["Time_QLBitmask_ms"] = p["QuayLuiBitmask"].values
sp["Speedup_QLMang_vs_VC"] = sp.Time_VetCan_ms / sp.Time_QLMang_ms
sp["Speedup_QLBit_vs_QLMang"] = sp.Time_QLMang_ms / sp.Time_QLBitmask_ms
sp["Speedup_QLBit_vs_VC"] = sp.Time_VetCan_ms / sp.Time_QLBitmask_ms

# Sheet 4: so sánh thời gian tìm 1 nghiệm
so = tim.pivot(index="n", columns="giai_thuat", values="time_mean_ms").reset_index()

with pd.ExcelWriter(a.out, engine="openpyxl") as w:
    for ten, d in (("1_DemNghiem_ChiTiet", dem), ("2_DemNghiem_Speedup", sp),
                   ("3_Tim1Nghiem_ChiTiet", tim), ("4_Tim1Nghiem_SoSanhTime", so)):
        d.to_excel(w, sheet_name=ten, index=False)
        ws = w.sheets[ten]
        ws.freeze_panes = "A2"
        for c in ws[1]:
            c.font = Font(bold=True, color="FFFFFF"); c.fill = PatternFill("solid", fgColor="305496")
            c.alignment = Alignment(horizontal="center", wrap_text=True)
        for i, col in enumerate(d.columns, 1):
            ws.column_dimensions[get_column_letter(i)].width = max(12, min(30, len(str(col)) + 3))
            for cell in ws[get_column_letter(i)][1:]:
                if isinstance(cell.value, float): cell.number_format = "#,##0.0000"
                elif isinstance(cell.value, int) and cell.value > 9999: cell.number_format = "#,##0"
print("Da tao", a.out)
