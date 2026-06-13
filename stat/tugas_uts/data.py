import pandas as pd
from tabulate import tabulate as tb

df = pd.read_csv('student_spending.csv')
df = df[df['gender'] != 'Non-binary'].reset_index(drop=True)
df['student'] = df.index + 1

kolom_terurut = ['student'] + [col for col in df.columns if col != 'student']
df = df[kolom_terurut]

k = 17000
df['Mahasiswa'] = df['student']
df['Umur'] = df['age']
df['Prodi'] = df['major']
df['Pemasukan Bulanan'] = df['monthly_income'] * k
df['Makanan'] = df['food'] * k
df['Transportasi'] = df['transportation'] * k
df['Hiburan'] = df['entertainment'] * k
df['Kesehatan & Kebugaran'] = df['health_wellness'] * k

df['Pemasukan Bulanan'] = df['Pemasukan Bulanan'].apply(lambda x: "{:,}".format(int(x)).replace(',', '.'))
df['Makanan'] = df['Makanan'].apply(lambda x: "{:,}".format(int(x)).replace(',', '.'))
df['Transportasi'] = df['Transportasi'].apply(lambda x: "{:,}".format(int(x)).replace(',', '.'))
df['Hiburan'] = df['Hiburan'].apply(lambda x: "{:,}".format(int(x)).replace(',', '.'))
df['Kesehatan & Kebugaran'] = df['Kesehatan & Kebugaran'].apply(lambda x: "{:,}".format(int(x)).replace(',', '.'))

kolom_pilihan = ['Mahasiswa', 'Umur', 'Prodi', 'Pemasukan Bulanan', 'Makanan', 'Transportasi', 'Hiburan', 'Kesehatan & Kebugaran']
data_sampel = df[kolom_pilihan].head(10)

print("\n")
print(tb(data_sampel, headers='keys', tablefmt='grid', showindex=False, stralign='left', numalign='left'))
print("\n")