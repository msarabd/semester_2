CREATE DATABASE bda1;

use bda1;


CREATE TABLE Pelanggan (
    ID_Pelanggan VARCHAR(10) PRIMARY KEY,
    Nama_Pelanggan VARCHAR(100) NOT NULL,
    Email VARCHAR(50) UNIQUE NOT NULL,
    No_Telepon VARCHAR(15),
    Password VARCHAR(100) NOT NULL,
    Tanggal_Daftar DATE,
    Alamat VARCHAR(200)
);

CREATE TABLE Maskapai (
    ID_Maskapai VARCHAR(10) PRIMARY KEY,
    Nama_Maskapai VARCHAR(100) NOT NULL,
    Kode_Maskapai VARCHAR(10) UNIQUE NOT NULL,
    Negara VARCHAR(50)
);

CREATE TABLE Bandara (
    ID_Bandara VARCHAR(10) PRIMARY KEY,
    Nama_Bandara VARCHAR(100) NOT NULL,
    Kode_Bandara VARCHAR(10) UNIQUE NOT NULL,
    Kota VARCHAR(50),
    Negara VARCHAR(50),
    Zona_Waktu VARCHAR(50)
);

CREATE TABLE Metode_Pembayaran (
    ID_Metode VARCHAR(10) PRIMARY KEY,
    Nama_Metode VARCHAR(50) NOT NULL,
    Deskripsi VARCHAR(100)
);


CREATE TABLE Penerbangan (
    ID_Penerbangan VARCHAR(10) PRIMARY KEY,
    Kode_Penerbangan VARCHAR(10) UNIQUE NOT NULL,
    Tanggal_Berangkat DATE,
    Waktu_Berangkat TIME,
    Waktu_Tiba TIME,
    Status_Penerbangan VARCHAR(20),
    ID_Maskapai VARCHAR(10),
    ID_Bandara_Asal VARCHAR(10),
    ID_Bandara_Tujuan VARCHAR(10),
    FOREIGN KEY (ID_Maskapai) REFERENCES Maskapai(ID_Maskapai),
    FOREIGN KEY (ID_Bandara_Asal) REFERENCES Bandara(ID_Bandara),
    FOREIGN KEY (ID_Bandara_Tujuan) REFERENCES Bandara(ID_Bandara)
);

CREATE TABLE Pemesanan (
    ID_Pemesanan VARCHAR(10) PRIMARY KEY,
    Tanggal_Pesan DATETIME,
    Jumlah_Tiket INT,
    Total_Harga DECIMAL(10,2),
    ID_Pelanggan VARCHAR(10),
    FOREIGN KEY (ID_Pelanggan) REFERENCES Pelanggan(ID_Pelanggan)
);


CREATE TABLE Kursi (
    ID_Kursi VARCHAR(10) PRIMARY KEY,
    Nomor_Kursi VARCHAR(10),
    Kelas VARCHAR(20),
    Status_Kursi VARCHAR(20),
    ID_Penerbangan VARCHAR(10),
    FOREIGN KEY (ID_Penerbangan) REFERENCES Penerbangan(ID_Penerbangan)
);

CREATE TABLE Detail_Pemesanan (
    ID_Detail VARCHAR(10) PRIMARY KEY,
    Nama_Penumpang VARCHAR(100),
    Nomor_Identitas VARCHAR(50),
    Harga_Satuan DECIMAL(10,2),
    ID_Pemesanan VARCHAR(10),
    ID_Kursi VARCHAR(10),
    FOREIGN KEY (ID_Pemesanan) REFERENCES Pemesanan(ID_Pemesanan) ON DELETE CASCADE,
    FOREIGN KEY (ID_Kursi) REFERENCES Kursi(ID_Kursi)
);

CREATE TABLE Pembayaran (
    ID_Pembayaran VARCHAR(10) PRIMARY KEY,
    Tanggal_Bayar DATETIME,
    Status_Bayar VARCHAR(20),
    Jumlah_Bayar DECIMAL(10,2),
    ID_Pemesanan VARCHAR(10),
    ID_Metode VARCHAR(10),
    FOREIGN KEY (ID_Pemesanan) REFERENCES Pemesanan(ID_Pemesanan),
    FOREIGN KEY (ID_Metode) REFERENCES Metode_Pembayaran(ID_Metode)
);



INSERT INTO Pelanggan (ID_Pelanggan, Nama_Pelanggan, Email, No_Telepon, Password, Tanggal_Daftar, Alamat) VALUES
('PLG-001', 'Budi Santoso', 'budi@mail.com', '081234567801', 'hashpass1', '2023-01-10', 'Jl. Sudirman 1, Jakarta'),
('PLG-002', 'Siti Aminah', 'siti@mail.com', '081234567802', 'hashpass2', '2023-01-11', 'Jl. Merdeka 2, Bandung'),
('PLG-003', 'Andi Wijaya', 'andi@mail.com', '081234567803', 'hashpass3', '2023-01-12', 'Jl. Pahlawan 3, Surabaya'),
('PLG-004', 'Dewi Lestari', 'dewi@mail.com', '081234567804', 'hashpass4', '2023-01-13', 'Jl. Diponegoro 4, Semarang'),
('PLG-005', 'Rudi Hartono', 'rudi@mail.com', '081234567805', 'hashpass5', '2023-01-14', 'Jl. Gajah Mada 5, Medan'),
('PLG-006', 'Maya Sari', 'maya@mail.com', '081234567806', 'hashpass6', '2023-01-15', 'Jl. Ahmad Yani 6, Makassar'),
('PLG-007', 'Iwan Fals', 'iwan@mail.com', '081234567807', 'hashpass7', '2023-01-16', 'Jl. Veteran 7, Bali'),
('PLG-008', 'Rina Nose', 'rina@mail.com', '081234567808', 'hashpass8', '2023-01-17', 'Jl. Imam Bonjol 8, Padang'),
('PLG-009', 'Tono Suprapto', 'tono@mail.com', '081234567809', 'hashpass9', '2023-01-18', 'Jl. Hasanuddin 9, Palembang'),
('PLG-010', 'Siska C', 'siska@mail.com', '081234567810', 'hashpass10', '2023-01-19', 'Jl. Hayam Wuruk 10, Yogyakarta');
SELECT * from pelanggan;

INSERT INTO Maskapai (ID_Maskapai, Nama_Maskapai, Kode_Maskapai, Negara) VALUES
('MSK-001', 'Garuda Indonesia', 'GA', 'Indonesia'),
('MSK-002', 'Citilink', 'QG', 'Indonesia'),
('MSK-003', 'Batik Air', 'ID', 'Indonesia'),
('MSK-004', 'Lion Air', 'JT', 'Indonesia'),
('MSK-005', 'AirAsia', 'QZ', 'Malaysia'),
('MSK-006', 'Singapore Airlines', 'SQ', 'Singapura'),
('MSK-007', 'Emirates', 'EK', 'UEA'),
('MSK-008', 'Qatar Airways', 'QR', 'Qatar'),
('MSK-009', 'Super Air Jet', 'IU', 'Indonesia'),
('MSK-010', 'Pelita Air', 'IP', 'Indonesia');
SELECT * from maskapai;

INSERT INTO Bandara (ID_Bandara, Nama_Bandara, Kode_Bandara, Kota, Negara, Zona_Waktu) VALUES
('BND-CGK', 'Soekarno-Hatta', 'CGK', 'Jakarta', 'Indonesia', 'WIB'),
('BND-DPS', 'Ngurah Rai', 'DPS', 'Denpasar', 'Indonesia', 'WITA'),
('BND-SUB', 'Juanda', 'SUB', 'Surabaya', 'Indonesia', 'WIB'),
('BND-KNO', 'Kualanamu', 'KNO', 'Medan', 'Indonesia', 'WIB'),
('BND-UPG', 'Sultan Hasanuddin', 'UPG', 'Makassar', 'Indonesia', 'WITA'),
('BND-YIA', 'Yogyakarta Intl', 'YIA', 'Yogyakarta', 'Indonesia', 'WIB'),
('BND-BPN', 'Sepinggan', 'BPN', 'Balikpapan', 'Indonesia', 'WITA'),
('BND-SIN', 'Changi Airport', 'SIN', 'Singapura', 'Singapura', 'SGT'),
('BND-KUL', 'KLIA', 'KUL', 'Kuala Lumpur', 'Malaysia', 'MYT'),
('BND-DXB', 'Dubai Intl', 'DXB', 'Dubai', 'UEA', 'GST');
SELECT * from bandara;

INSERT INTO Metode_Pembayaran (ID_Metode, Nama_Metode, Deskripsi) VALUES
('MTD-001', 'Bank Transfer BCA', 'Transfer via Virtual Account BCA'),
('MTD-002', 'Bank Transfer Mandiri', 'Transfer via Virtual Account Mandiri'),
('MTD-003', 'Bank Transfer BNI', 'Transfer via Virtual Account BNI'),
('MTD-004', 'Credit Card Visa', 'Pembayaran menggunakan kartu kredit Visa'),
('MTD-005', 'Credit Card Mastercard', 'Pembayaran menggunakan kartu kredit Mastercard'),
('MTD-006', 'GoPay', 'E-Wallet GoPay'),
('MTD-007', 'OVO', 'E-Wallet OVO'),
('MTD-008', 'Dana', 'E-Wallet Dana'),
('MTD-009', 'ShopeePay', 'E-Wallet ShopeePay'),
('MTD-010', 'Indomaret', 'Pembayaran tunai di gerai Indomaret');
select * from Metode_Pembayaran;

INSERT INTO Penerbangan (ID_Penerbangan, Kode_Penerbangan, Tanggal_Berangkat, Waktu_Berangkat, Waktu_Tiba, Status_Penerbangan, ID_Maskapai, ID_Bandara_Asal, ID_Bandara_Tujuan) VALUES
('PNB-001', 'GA-101', '2026-05-01', '08:00:00', '09:30:00', 'Scheduled', 'MSK-001', 'BND-CGK', 'BND-SUB'),
('PNB-002', 'GA-102', '2026-05-01', '10:00:00', '12:50:00', 'Scheduled', 'MSK-001', 'BND-CGK', 'BND-DPS'),
('PNB-003', 'QG-201', '2026-05-02', '07:15:00', '08:45:00', 'Scheduled', 'MSK-002', 'BND-SUB', 'BND-CGK'),
('PNB-004', 'ID-301', '2026-05-02', '14:00:00', '16:15:00', 'Scheduled', 'MSK-003', 'BND-CGK', 'BND-KNO'),
('PNB-005', 'JT-401', '2026-05-03', '06:00:00', '09:20:00', 'Scheduled', 'MSK-004', 'BND-CGK', 'BND-UPG'),
('PNB-006', 'QZ-501', '2026-05-03', '09:00:00', '12:00:00', 'Scheduled', 'MSK-005', 'BND-KUL', 'BND-DPS'),
('PNB-007', 'SQ-601', '2026-05-04', '18:00:00', '20:45:00', 'Scheduled', 'MSK-006', 'BND-SIN', 'BND-CGK'),
('PNB-008', 'EK-701', '2026-05-04', '23:00:00', '06:30:00', 'Scheduled', 'MSK-007', 'BND-DXB', 'BND-CGK'),
('PNB-009', 'IU-801', '2026-05-05', '11:00:00', '12:15:00', 'Scheduled', 'MSK-009', 'BND-CGK', 'BND-YIA'),
('PNB-010', 'IP-901', '2026-05-05', '13:00:00', '16:00:00', 'Scheduled', 'MSK-010', 'BND-CGK', 'BND-BPN');
SELECT * from penerbangan;

INSERT INTO Kursi (ID_Kursi, Nomor_Kursi, Kelas, Status_Kursi, ID_Penerbangan) VALUES
('KRS-001', '1A', 'First Class', 'Booked', 'PNB-001'),
('KRS-002', '1B', 'First Class', 'Available', 'PNB-001'),
('KRS-003', '12A', 'Economy', 'Booked', 'PNB-002'),
('KRS-004', '12B', 'Economy', 'Booked', 'PNB-002'),
('KRS-005', '5C', 'Business', 'Available', 'PNB-003'),
('KRS-006', '15F', 'Economy', 'Booked', 'PNB-004'),
('KRS-007', '22A', 'Economy', 'Booked', 'PNB-005'),
('KRS-008', '2A', 'Business', 'Booked', 'PNB-006'),
('KRS-009', '31J', 'Economy', 'Booked', 'PNB-007'),
('KRS-010', '8K', 'Business', 'Booked', 'PNB-008');
SELECT * from kursi;

INSERT INTO Pemesanan (ID_Pemesanan, Tanggal_Pesan, Jumlah_Tiket, Total_Harga, ID_Pelanggan) VALUES
('PMS-001', '2026-04-15 10:00:00', 1, 2500000.00, 'PLG-001'),
('PMS-002', '2026-04-16 11:30:00', 2, 1800000.00, 'PLG-002'),
('PMS-003', '2026-04-17 09:15:00', 0, 0.00, 'PLG-003'), 
('PMS-004', '2026-04-18 14:20:00', 1, 1200000.00, 'PLG-004'),
('PMS-005', '2026-04-19 16:45:00', 1, 850000.00, 'PLG-005'),
('PMS-006', '2026-04-20 08:00:00', 1, 1500000.00, 'PLG-006'),
('PMS-007', '2026-04-21 19:30:00', 1, 4500000.00, 'PLG-007'),
('PMS-008', '2026-04-22 21:00:00', 1, 12000000.00, 'PLG-008'),
('PMS-009', '2026-04-23 10:10:00', 1, 750000.00, 'PLG-009'),
('PMS-010', '2026-04-24 13:50:00', 1, 950000.00, 'PLG-010');
SELECT * from pemesanan;

INSERT INTO Detail_Pemesanan (ID_Detail, Nama_Penumpang, Nomor_Identitas, Harga_Satuan, ID_Pemesanan, ID_Kursi) VALUES
('DTL-001', 'Budi Santoso', 'KTP1234567890', 2500000.00, 'PMS-001', 'KRS-001'),
('DTL-002', 'Siti Aminah', 'KTP0987654321', 900000.00, 'PMS-002', 'KRS-003'),
('DTL-003', 'Anak Siti', 'KIA1122334455', 900000.00, 'PMS-002', 'KRS-004'),
('DTL-004', 'Dewi Lestari', 'KTP5566778899', 1200000.00, 'PMS-004', 'KRS-006'),
('DTL-005', 'Rudi Hartono', 'KTP6677889900', 850000.00, 'PMS-005', 'KRS-007'),
('DTL-006', 'Maya Sari', 'PASSPORT12345', 1500000.00, 'PMS-006', 'KRS-008'),
('DTL-007', 'Iwan Fals', 'PASSPORT67890', 4500000.00, 'PMS-007', 'KRS-009'),
('DTL-008', 'Rina Nose', 'PASSPORT54321', 12000000.00, 'PMS-008', 'KRS-010'),
('DTL-009', 'Tono Suprapto', 'KTP9988776655', 750000.00, 'PMS-009', NULL), 
('DTL-010', 'Siska C', 'KTP3344556677', 950000.00, 'PMS-010', NULL);
select * from detail_Pemesanan;

INSERT INTO Pembayaran (ID_Pembayaran, Tanggal_Bayar, Status_Bayar, Jumlah_Bayar, ID_Pemesanan, ID_Metode) VALUES
('PAY-001', '2026-04-15 10:05:00', 'Success', 2500000.00, 'PMS-001', 'MTD-001'),
('PAY-002', '2026-04-16 11:35:00', 'Success', 1800000.00, 'PMS-002', 'MTD-004'),
('PAY-003', '2026-04-17 09:20:00', 'Fail ed', 0.00, 'PMS-003', 'MTD-002'),
('PAY-004', '2026-04-18 14:25:00', 'Success', 1200000.00, 'PMS-004', 'MTD-006'),
('PAY-005', '2026-04-19 16:50:00', 'Success', 850000.00, 'PMS-005', 'MTD-003'),
('PAY-006', '2026-04-20 08:05:00', 'Success', 1500000.00, 'PMS-006', 'MTD-005'),
('PAY-007', '2026-04-21 19:35:00', 'Success', 4500000.00, 'PMS-007', 'MTD-004'),
('PAY-008', '2026-04-22 21:05:00', 'Success', 12000000.00, 'PMS-008', 'MTD-005'),
('PAY-009', '2026-04-23 10:15:00', 'Pending', 750000.00, 'PMS-009', 'MTD-001'),
('PAY-010', '2026-04-24 13:55:00', 'Pending', 950000.00, 'PMS-010', 'MTD-007');
SELECT * from pembayaran;

SELECT ID_PEMESANAN, TOTAL_HARGA 
FROM PEMESANAN WHERE TOTAL_HARGA IN 
(SELECT MIN(TOTAL_HARGA) FROM PEMESANAN);

SELECT ID_PEMESANAN, TOTAL_HARGA 
FROM PEMESANAN WHERE TOTAL_HARGA IN 
(SELECT MAX(TOTAL_HARGA) FROM PEMESANAN);