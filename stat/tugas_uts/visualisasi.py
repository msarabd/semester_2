import pandas as pd
import matplotlib.pyplot as plt

df = pd.read_csv('student_spending.csv')
df = df[df['gender'] != 'Non-binary'].reset_index(drop=True)

k = 17000 
df['Makanan'] = df['food'] * k
df['Transportasi'] = df['transportation'] * k
df['Hiburan'] = df['entertainment'] * k
df['Kesehatan & Kebugaran'] = df['health_wellness'] * k

kolom_analisis = ['Makanan', 'Transportasi', 'Hiburan', 'Kesehatan & Kebugaran']
data_sampel = df[kolom_analisis].head(10)

nilai_min = data_sampel.min()
nilai_max = data_sampel.max()
nilai_mean = data_sampel.mean()

# ====================================================================
# GRAFIK 1: KHUSUS NILAI MINIMUM (MIN)
# ====================================================================
plt.figure(figsize=(8, 5))
bar_min = plt.bar(kolom_analisis, nilai_min, color='#ff9999', edgecolor='black', width=0.5)

for bar in bar_min:
    yval = bar.get_height()
    plt.text(bar.get_x() + bar.get_width()/2, yval + 5000, f"Rp {int(yval):,}".replace(',', '.'), 
             ha='center', va='bottom', fontsize=10, fontweight='bold')

plt.title('Analisis Nilai Minimum (Min) Pengeluaran Mahasiswa\n(10 Sampel Pertama)', fontsize=12, fontweight='bold', pad=15)
plt.ylabel('Jumlah Pengeluaran (Rp)', fontsize=11)
plt.ylim(0, max(nilai_min) * 1.2)
plt.grid(axis='y', linestyle='--', alpha=0.5)

plt.gca().set_yticklabels(['{:,}'.format(int(x)).replace(',', '.') for x in plt.gca().get_yticks()])
plt.tight_layout()
plt.savefig('01_minimum_pengeluaran.png', dpi=300)
plt.show()

# ====================================================================
# GRAFIK 2: KHUSUS NILAI MAKSIMUM (MAX)
# ====================================================================
plt.figure(figsize=(8, 5))
bar_max = plt.bar(kolom_analisis, nilai_max, color='#6bbf75', edgecolor='black', width=0.5)

for bar in bar_max:
    yval = bar.get_height()
    plt.text(bar.get_x() + bar.get_width()/2, yval + 10000, f"Rp {int(yval):,}".replace(',', '.'), 
             ha='center', va='bottom', fontsize=10, fontweight='bold')

plt.title('Analisis Nilai Maksimum (Max) Pengeluaran Mahasiswa\n(10 Sampel Pertama)', fontsize=12, fontweight='bold', pad=15)
plt.ylabel('Jumlah Pengeluaran (Rp)', fontsize=11)
plt.ylim(0, max(nilai_max) * 1.2)
plt.grid(axis='y', linestyle='--', alpha=0.5)

plt.gca().set_yticklabels(['{:,}'.format(int(x)).replace(',', '.') for x in plt.gca().get_yticks()])
plt.tight_layout()
plt.savefig('02_maksimum_pengeluaran.png', dpi=300)
plt.show()

# ====================================================================
# GRAFIK 3: KHUSUS NILAI RATA-RATA (MEAN)
# ====================================================================
plt.figure(figsize=(8, 5))
bar_mean = plt.bar(kolom_analisis, nilai_mean, color='#66b3ff', edgecolor='black', width=0.5)

for bar in bar_mean:
    yval = bar.get_height()
    plt.text(bar.get_x() + bar.get_width()/2, yval + 10000, f"Rp {int(yval):,}".replace(',', '.'), 
             ha='center', va='bottom', fontsize=10, fontweight='bold')

plt.title('Analisis Nilai Rata-Rata (Mean) Pengeluaran Mahasiswa\n(10 Sampel Pertama)', fontsize=12, fontweight='bold', pad=15)
plt.ylabel('Jumlah Pengeluaran (Rp)', fontsize=11)
plt.ylim(0, max(nilai_mean) * 1.2)
plt.grid(axis='y', linestyle='--', alpha=0.5)

plt.gca().set_yticklabels(['{:,}'.format(int(x)).replace(',', '.') for x in plt.gca().get_yticks()])

plt.tight_layout()
plt.savefig('03_mean_pengeluaran.png', dpi=300)
plt.show()

# ====================================================================
# GRAFIK 4: KHUSUS STANDAR DEVIASI (STD)
# ====================================================================
nilai_std = data_sampel.std()
plt.figure(figsize=(8, 5))
bar_std = plt.bar(kolom_analisis, nilai_std, color='#purple', edgecolor='black', width=0.5)

for bar in bar_std:
    bar.set_facecolor('#d1b3ff')
    yval = bar.get_height()
    plt.text(bar.get_x() + bar.get_width()/2, yval + 5000, f"Rp {int(yval):,}".replace(',', '.'), 
             ha='center', va='bottom', fontsize=10, fontweight='bold')

plt.title('Analisis Standar Deviasi (Std) Pengeluaran Mahasiswa\n(10 Sampel Pertama)', fontsize=12, fontweight='bold', pad=15)
plt.ylabel('Nilai Standar Deviasi (Rp)', fontsize=11)
plt.ylim(0, max(nilai_std) * 1.2)
plt.grid(axis='y', linestyle='--', alpha=0.5)

plt.gca().set_yticklabels(['{:,}'.format(int(x)).replace(',', '.') for x in plt.gca().get_yticks()])
plt.tight_layout()
plt.savefig('04_std_pengeluaran.png', dpi=300)
plt.show()