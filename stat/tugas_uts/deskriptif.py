import pandas as pd
from tabulate import tabulate as tb

df = pd.read_csv('student_spending.csv')
df = df[df['gender'] != 'Non-binary'].reset_index(drop=True)

k = 17000
df['Makanan'] = df['food'] * k
df['Transportasi'] = df['transportation'] * k
df['Hiburan'] = df['entertainment'] * k
df['Kesehatan & Kebugaran'] = df['health_wellness'] * k

kolom_analisis = ['Makanan', 'Transportasi', 'Hiburan', 'Kesehatan & Kebugaran']
data_sampel = df[kolom_analisis].head(10)

statistik_hasil = data_sampel[kolom_analisis].describe()
for col in kolom_analisis:
    statistik_hasil[col] = statistik_hasil[col].apply(lambda x: "{:,}".format(int(x)).replace(',', '.'))

tabel_rapi = statistik_hasil.reset_index().rename(columns={'index': 'Statistik'})
print("\n")
print(tb(tabel_rapi, headers='keys', tablefmt='grid', showindex=False))
print("\n")