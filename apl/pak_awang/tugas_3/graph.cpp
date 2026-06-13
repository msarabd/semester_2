#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <limits>

using namespace std;

// Struktur Data untuk menyimpan Sisi (Edge)
struct Edge {
    int tujuan;   // Indeks simpul tujuan (0 hingga V-1)
    int jarak;    // Jarak dalam meter (m)
    double waktu; // Waktu dalam menit (menit)
};

string formatWaktu(double w) {
    string s = to_string(w);
    s.erase(s.find_last_not_of('0') + 1, string::npos);
    if (s.back() == '.') s.pop_back();
    return s;
}

// Utilitas Formatting
string centerText(string text, int width) {
    int panjang = text.length();
    if (panjang >= width)
        return text;
    int kiri = (width - panjang) / 2;
    int kanan = width - panjang - kiri;
    return string(kiri, ' ') + text + string(kanan, ' ');
}

void garis(int lebar) {
    for (int i = 0; i < lebar; i++) {
        cout << "-";
    }
    cout << endl;
}

class Graph {
private:
    int jumlahVertex;
    vector<string> kodeFakultas;
    vector<string> namaFakultas;
    vector<vector<Edge>> adjList;

    void dfsHelper(int curr, int tujuan, vector<int>& ruteSekarang, double bobotSekarang, bool optimasiJarak,
                   vector<int>& ruteTerbaik, double& bobotMaksimal, vector<bool>& dikunjungi) {
        
        dikunjungi[curr] = true;
        ruteSekarang.push_back(curr);

        if (curr == tujuan) {
            if (bobotSekarang > bobotMaksimal) {
                bobotMaksimal = bobotSekarang;
                ruteTerbaik = ruteSekarang;
            }
        } else {
            for (const auto& edge : adjList[curr]) {
                if (!dikunjungi[edge.tujuan]) {
                    double w = optimasiJarak ? (double)edge.jarak : edge.waktu;
                    dfsHelper(edge.tujuan, tujuan, ruteSekarang, bobotSekarang + w, optimasiJarak, ruteTerbaik, bobotMaksimal, dikunjungi);
                }
            }
        }

        ruteSekarang.pop_back();
        dikunjungi[curr] = false;
    }

    vector<string> formatKoneksiLines(const vector<Edge>& edges, int max_len) {
        vector<string> lines;
        if (edges.empty()) {
            lines.push_back("");
            return lines;
        }

        string currentLine = "";
        for (size_t j = 0; j < edges.size(); ++j) {
            // Tampilkan informasi jarak & waktu secara lengkap
            string item = kodeFakultas[edges[j].tujuan] + " (" + to_string(edges[j].jarak) + "m/" + formatWaktu(edges[j].waktu) + "m)";
            if (j != edges.size() - 1) {
                item += ", ";
            }

            if (currentLine.empty()) {
                currentLine = item;
            } else if (currentLine.length() + item.length() <= static_cast<size_t>(max_len)) {
                currentLine += item;
            } else {
                lines.push_back(currentLine);
                currentLine = item;
            }
        }
        if (!currentLine.empty()) {
            lines.push_back(currentLine);
        }
        return lines;
    }

public:
    Graph(int v) {
        jumlahVertex = v;
        adjList.resize(v);
        kodeFakultas.resize(v);
        namaFakultas.resize(v);

        inisialisasiSimpul(0, "RKT", "Rektorat (Simpul Tengah)");
        inisialisasiSimpul(1, "FK", "Fakultas Kedokteran");
        inisialisasiSimpul(2, "FT", "Fakultas Teknik");
        inisialisasiSimpul(3, "Farmasi", "Fakultas Farmasi");
        inisialisasiSimpul(4, "FKM", "Fakultas Kesehatan Masyarakat");
        inisialisasiSimpul(5, "FH", "Fakultas Hukum");
        inisialisasiSimpul(6, "FPIK", "Fakultas Perikanan dan Ilmu Kelautan");
        inisialisasiSimpul(7, "FKIP", "Fakultas Keguruan dan Ilmu Pendidikan");
        inisialisasiSimpul(8, "FEB", "Fakultas Ekonomi dan Bisnis");
        inisialisasiSimpul(9, "FIB", "Fakultas Ilmu Budaya");
        inisialisasiSimpul(10, "Faperta", "Fakultas Pertanian");
        inisialisasiSimpul(11, "Fahutan", "Fakultas Kehutanan");
        inisialisasiSimpul(12, "FMIPA", "Fakultas Matematika dan Ilmu Pengetahuan Alam");
        inisialisasiSimpul(13, "FKTI", "Fakultas Ilmu Komputer dan Teknologi Informasi");
    }

    void inisialisasiSimpul(int indeks, string kode, string nama) {
        kodeFakultas[indeks] = kode;
        namaFakultas[indeks] = nama;
    }

    void tambahEdge(int asal, int tujuan, int jarak, double waktu) {
        adjList[asal].push_back({tujuan, jarak, waktu});
        adjList[tujuan].push_back({asal, jarak, waktu}); // Graf tak berarah (timbal balik)
    }

    int getJumlahVertex() const {
        return jumlahVertex;
    }

    string getKodeFakultas(int indeks) const {
        if (indeks >= 0 && indeks < jumlahVertex) return kodeFakultas[indeks];
        return "";
    }

    string getNamaFakultas(int indeks) const {
        if (indeks >= 0 && indeks < jumlahVertex) return namaFakultas[indeks];
        return "";
    }

    int cariIndeksFakultas(string kode) {
        transform(kode.begin(), kode.end(), kode.begin(), ::toupper);
        for (int i = 0; i < jumlahVertex; i++) {
            if (kodeFakultas[i] == kode) return i;
        }
        return -1;
    }

    // Fungsi visualisasi data graf dalam bentuk tabel
    void tampilGraph() {
        cout << "\n";
        garis(117);
        cout << centerText("DAFTAR SIMPUL DAN KONEKSI KAMPUS MULAWARMAN (LENGKAP)", 117) << endl;
        garis(117);
        cout << "|" << centerText("No", 4)
             << "|" << centerText("Kode", 8)
             << "|" << centerText("Nama Fakultas / Unit", 48)
             << "|" << centerText("Terhubung Ke (Jarak / Waktu)", 52) << "|" << endl;
        garis(117);

        for (int i = 0; i < jumlahVertex; i++) {
            vector<string> koneksiLines = formatKoneksiLines(adjList[i], 50);
            cout << "|" << centerText(to_string(i), 4)
                 << "|" << centerText(kodeFakultas[i], 8)
                 << "|" << " " << left << setw(46) << namaFakultas[i]
                 << "|" << " " << left << setw(50) << koneksiLines[0] << " |" << endl;
            for (size_t l = 1; l < koneksiLines.size(); ++l) {
                cout << "|" << centerText("", 4)
                     << "|" << centerText("", 8)
                     << "|" << " " << left << setw(46) << ""
                     << "|" << " " << left << setw(50) << koneksiLines[l] << " |" << endl;
            }
            garis(117);
        }
        cout << "\n";
    }

    // Algoritma Dijkstra untuk mencari rute terpendek
    vector<int> hitungDijkstra(int asal, int tujuan, bool optimasiJarak, int& totalJarak, double& totalWaktu) {
        vector<double> dist(jumlahVertex, 1e9);
        vector<int> parent(jumlahVertex, -1);
        priority_queue<pair<double, int>, vector<pair<double, int>>, greater<pair<double, int>>> pq;

        dist[asal] = 0;
        pq.push({0, asal});

        while (!pq.empty()) {
            int u = pq.top().second;
            double d = pq.top().first;
            pq.pop();

            if (d > dist[u]) continue;
            if (u == tujuan) break;

            for (const auto& edge : adjList[u]) {
                double weight = optimasiJarak ? (double)edge.jarak : edge.waktu;
                if (dist[u] + weight < dist[edge.tujuan]) {
                    dist[edge.tujuan] = dist[u] + weight;
                    parent[edge.tujuan] = u;
                    pq.push({dist[edge.tujuan], edge.tujuan});
                }
            }
        }

        vector<int> rute;
        if (dist[tujuan] == 1e9) return rute;

        int curr = tujuan;
        while (curr != -1) {
            rute.push_back(curr);
            curr = parent[curr];
        }
        reverse(rute.begin(), rute.end());

        // Hitung total akumulasi
        totalJarak = 0;
        totalWaktu = 0;
        for (size_t i = 0; i < rute.size() - 1; ++i) {
            int u = rute[i];
            int v = rute[i + 1];
            for (const auto& edge : adjList[u]) {
                if (edge.tujuan == v) {
                    totalJarak += edge.jarak;
                    totalWaktu += edge.waktu;
                    break;
                }
            }
        }

        return rute;
    }

    // Algoritma DFS Terpanjang Sederhana (tanpa siklus)
    vector<int> hitungJalurTerpanjang(int asal, int tujuan, bool optimasiJarak, int& totalJarak, double& totalWaktu) {
        vector<int> ruteSekarang;
        vector<int> ruteTerbaik;
        double bobotMaksimal = -1;
        vector<bool> dikunjungi(jumlahVertex, false);

        dfsHelper(asal, tujuan, ruteSekarang, 0, optimasiJarak, ruteTerbaik, bobotMaksimal, dikunjungi);

        // Hitung total akumulasi
        totalJarak = 0;
        totalWaktu = 0;
        if (!ruteTerbaik.empty()) {
            for (size_t i = 0; i < ruteTerbaik.size() - 1; ++i) {
                int u = ruteTerbaik[i];
                int v = ruteTerbaik[i + 1];
                for (const auto& edge : adjList[u]) {
                    if (edge.tujuan == v) {
                        totalJarak += edge.jarak;
                        totalWaktu += edge.waktu;
                        break;
                    }
                }
            }
        }

        return ruteTerbaik;
    }

    void cetakDetailRute(const vector<int>& rute, bool optimasiJarak) {
        if (rute.empty()) return;
        cout << "   Rute  : ";
        cout << getKodeFakultas(rute[0]);
        for (size_t i = 0; i < rute.size() - 1; ++i) {
            int u = rute[i];
            int v = rute[i + 1];
            double weight = 0;
            for (const auto& edge : adjList[u]) {
                if (edge.tujuan == v) {
                    weight = optimasiJarak ? (double)edge.jarak : edge.waktu;
                    break;
                }
            }
            if (optimasiJarak) {
                cout << " --(" << (int)weight << "m)--> ";
            } else {
                cout << " --(" << formatWaktu(weight) << "min)--> ";
            }
            cout << getKodeFakultas(v);
        }
        cout << "\n";
    }
};

int main() {

    Graph g(14);

    g.tambahEdge(0, 8, 128, 1.5);   // RKT - FEB
    g.tambahEdge(0, 6, 292, 4.0);   // RKT - FPIK
    g.tambahEdge(0, 7, 313, 4.0);   // RKT - FKIP
    g.tambahEdge(8, 6, 341, 4.5);   // FEB - FPIK
    g.tambahEdge(8, 1, 360, 5.0);   // FEB - FK
    g.tambahEdge(8, 10, 168, 2.0);  // FEB - FAPERTA
    g.tambahEdge(10, 1, 384, 5.0);  // FAPERTA - FK
    g.tambahEdge(10, 9, 646, 8.5);  // FAPERTA - FIB
    g.tambahEdge(10, 12, 695, 9.5); // FAPERTA - FMIPA
    g.tambahEdge(12, 9, 389, 5.0);  // FMIPA - FIB
    g.tambahEdge(12, 11, 410, 5.5); // FMIPA - FAHUTAN
    g.tambahEdge(11, 7, 330, 4.5);  // FAHUTAN - FKIP
    g.tambahEdge(7, 6, 288, 4.0);   // FKIP - FPIK
    g.tambahEdge(6, 1, 333, 4.5);   // FPIK - FK
    g.tambahEdge(6, 13, 260, 3.5);  // FPIK - FKTI
    g.tambahEdge(13, 1, 441, 6.0);  // FKTI - FK
    g.tambahEdge(13, 2, 216, 3.0);  // FKTI - FT
    g.tambahEdge(2, 5, 213, 3.0);   // FT - FH
    g.tambahEdge(5, 3, 231, 3.0);   // FH - FARMASI
    g.tambahEdge(3, 4, 8, 0.1);     // FARMASI - FKM

    // Set Default Awal pencarian
    int simpulAsal = 0;     // RKT
    int simpulTujuan = 3;   // Farmasi
    bool optimasiJarak = true;

    while (true) {
#ifdef _WIN32
        system("cls");
#else
        system("clear");
#endif

        cout << "=====================================================================================================================\n";
        cout << centerText("APLIKASI RUTE TERPENDEK DIJKSTRA & DFS KAMPUS UNMUL", 117) << endl;
        cout << "=====================================================================================================================\n";

        g.tampilGraph();

        cout << "Pengaturan Rute Aktif:\n";
        cout << "  * Simpul Asal   : [" << simpulAsal << "] " << g.getKodeFakultas(simpulAsal) << " - " << g.getNamaFakultas(simpulAsal) << "\n";
        cout << "  * Simpul Tujuan : [" << simpulTujuan << "] " << g.getKodeFakultas(simpulTujuan) << " - " << g.getNamaFakultas(simpulTujuan) << "\n";
        cout << "  * Optimasi      : " << (optimasiJarak ? "Jarak Terpendek (meter)" : "Waktu Tercepat (menit)") << "\n\n";

        cout << "Daftar Pilihan Menu:\n";
        cout << "  [1] Ubah Titik Asal (Start Node)\n";
        cout << "  [2] Ubah Titik Tujuan (Destination Node)\n";
        cout << "  [3] Kriteria Optimasi (Jarak / Waktu)\n";
        cout << "  [4] Eksekusi Analisis Rute (Dijkstra & DFS)\n";
        cout << "  [5] Keluar\n\n";
        cout << "Masukkan pilihan menu [1-5]: ";

        int pilihan;
        if (!(cin >> pilihan)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (pilihan == 5) {
            cout << "\nProgram selesai. Terima kasih!\n";
            break;
        }

        if (pilihan == 1) {
            cout << "\nMasukkan nomor indeks simpul asal [0-13]: ";
            int idx;
            if (cin >> idx) {
                if (idx >= 0 && idx < g.getJumlahVertex()) {
                    simpulAsal = idx;
                } else {
                    cout << "Error: Indeks di luar rentang! Tekan Enter...";
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cin.get();
                }
            } else {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
        }
        else if (pilihan == 2) {
            cout << "\nMasukkan nomor indeks simpul tujuan [0-13]: ";
            int idx;
            if (cin >> idx) {
                if (idx >= 0 && idx < g.getJumlahVertex()) {
                    if (idx == simpulAsal) {
                        cout << "Error: Simpul tujuan tidak boleh sama dengan asal! Tekan Enter...";
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        cin.get();
                    } else {
                        simpulTujuan = idx;
                    }
                } else {
                    cout << "Error: Indeks di luar rentang! Tekan Enter...";
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cin.get();
                }
            } else {
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
            }
        }
        else if (pilihan == 3) {
            optimasiJarak = !optimasiJarak;
        }
        else if (pilihan == 4) {
            int dJarak = 0; double dWaktu = 0;
            int pJarak = 0; double pWaktu = 0;

            cout << "\nMengeksekusi perhitungan rute rujukan...\n";
            vector<int> ruteTerpendek = g.hitungDijkstra(simpulAsal, simpulTujuan, optimasiJarak, dJarak, dWaktu);
            vector<int> ruteTerpanjang = g.hitungJalurTerpanjang(simpulAsal, simpulTujuan, optimasiJarak, pJarak, pWaktu);

            garis(117);
            cout << centerText("HASIL ANALISIS LINTASAN NAVIGASI", 117) << endl;
            garis(117);
            cout << "Kriteria Optimasi: " << (optimasiJarak ? "JARAK (meter)" : "WAKTU (menit)") << "\n\n";

            cout << "1. JALUR TERPENDEK (DIJKSTRA):\n";
            if (!ruteTerpendek.empty()) {
                g.cetakDetailRute(ruteTerpendek, optimasiJarak);
                cout << "   Jarak : " << dJarak << " meter\n";
                cout << "   Waktu : " << formatWaktu(dWaktu) << " menit\n";
            } else {
                cout << "   Jalur tidak ditemukan.\n";
            }

            cout << "\n2. JALUR TERPANJANG SEDERHANA (DFS BACKTRACKING):\n";
            cout << "   * Catatan: Algoritma ini mencari Simple Path (tanpa mengunjungi simpul yang sama dua kali).\n";
            if (!ruteTerpanjang.empty()) {
                g.cetakDetailRute(ruteTerpanjang, optimasiJarak);
                cout << "   Jarak : " << pJarak << " meter\n";
                cout << "   Waktu : " << formatWaktu(pWaktu) << " menit\n";
            } else {
                cout << "   Jalur tidak ditemukan.\n";
            }
            garis(117);
            cout << "\n";

            cout << "Tekan Enter untuk kembali ke menu utama...";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
        }
    }

    return 0;
}
