#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <limits>
#include <cmath>

using namespace std;

struct Edge {
    int tujuan;
    int jarak;  // meter
    double waktu;  // menit
};

string formatWaktu(double w) {
    string s = to_string(w);
    s.erase(s.find_last_not_of('0') + 1, string::npos);
    if (s.back() == '.') s.pop_back();
    return s;
}

struct NodeInfo {
    string kode;
    string nama;
    int x, y;   // posisi di kanvas SVG
};

string centerText(string text, int width) {
    int panjang = text.length();
    if (panjang >= width) return text;
    int kiri  = (width - panjang) / 2;
    int kanan = width - panjang - kiri;
    return string(kiri, ' ') + text + string(kanan, ' ');
}

void garis(int lebar) {
    for (int i = 0; i < lebar; i++) cout << "-";
    cout << endl;
}

const int V = 14;

NodeInfo nodesInfo[V] = {
    {"RKT",      "Rektorat (Simpul Tengah)",                      450, 360},
    {"FK",       "Fakultas Kedokteran",                           680, 120},
    {"FT",       "Fakultas Teknik",                               890, 350},
    {"Farmasi",  "Fakultas Farmasi",                             1040, 340},
    {"FKM",      "Fak. Kesehatan Masyarakat",                    1040, 420},
    {"FH",       "Fakultas Hukum",                                950, 440},
    {"FPIK",     "Fak. Perikanan dan Kelautan",                   650, 370},
    {"FKIP",     "Fak. Keguruan dan Ilmu Pend.",                  520, 480},
    {"FEB",      "Fak. Ekonomi dan Bisnis",                       500, 240},
    {"FIB",      "Fakultas Ilmu Budaya",                          120, 360},
    {"Faperta",  "Fakultas Pertanian",                            320, 160},
    {"Fahutan",  "Fakultas Kehutanan",                            250, 620},
    {"FMIPA",    "Fak. MIPA",                                     280, 460},
    {"FKTI",     "Fak. Ilmu Komputer dan TI",                     800, 280},
};

vector<Edge> adjList[V];

void tambahEdge(int asal, int tujuan, int jarak, double waktu) {
    adjList[asal].push_back({tujuan, jarak, waktu});
    adjList[tujuan].push_back({asal,  jarak, waktu});
}

void inisialisasiGraf() {
    tambahEdge(0, 8, 128, 1.5);   // RKT - FEB
    tambahEdge(0, 6, 292, 4.0);   // RKT - FPIK
    tambahEdge(0, 7, 313, 4.0);   // RKT - FKIP
    tambahEdge(8, 6, 341, 4.5);   // FEB - FPIK
    tambahEdge(8, 1, 360, 5.0);   // FEB - FK
    tambahEdge(8, 10, 168, 2.0);  // FEB - FAPERTA
    tambahEdge(10, 1, 384, 5.0);  // FAPERTA - FK
    tambahEdge(10, 9, 646, 8.5);  // FAPERTA - FIB
    tambahEdge(10, 12, 695, 9.5); // FAPERTA - FMIPA
    tambahEdge(12, 9, 389, 5.0);  // FMIPA - FIB
    tambahEdge(12, 11, 410, 5.5); // FMIPA - FAHUTAN
    tambahEdge(11, 7, 330, 4.5);  // FAHUTAN - FKIP
    tambahEdge(7, 6, 288, 4.0);   // FKIP - FPIK
    tambahEdge(6, 1, 333, 4.5);   // FPIK - FK
    tambahEdge(6, 13, 260, 3.5);  // FPIK - FKTI
    tambahEdge(13, 1, 441, 6.0);  // FKTI - FK
    tambahEdge(13, 2, 216, 3.0);  // FKTI - FT
    tambahEdge(2, 5, 213, 3.0);   // FT - FH
    tambahEdge(5, 3, 231, 3.0);   // FH - FARMASI
    tambahEdge(3, 4, 8, 0.1);     // FARMASI - FKM
}

//  ALGORITMA DIJKSTRA
vector<int> hitungDijkstra(int asal, int tujuan, bool optimasiJarak,
                            int& totalJarak, double& totalWaktu) {
    vector<double> dist(V, 1e9);
    vector<int> parent(V, -1);
    priority_queue<pair<double,int>, vector<pair<double,int>>, greater<>> pq;
    dist[asal] = 0;
    pq.push({0, asal});

    while (!pq.empty()) {
        auto [d, u] = pq.top(); pq.pop();
        if (d > dist[u]) continue;
        if (u == tujuan) break;
        for (const auto& e : adjList[u]) {
            double w = optimasiJarak ? (double)e.jarak : e.waktu;
            if (dist[u] + w < dist[e.tujuan]) {
                dist[e.tujuan] = dist[u] + w;
                parent[e.tujuan] = u;
                pq.push({dist[e.tujuan], e.tujuan});
            }
        }
    }

    vector<int> rute;
    if (dist[tujuan] == 1e9) return rute;
    for (int c = tujuan; c != -1; c = parent[c]) rute.push_back(c);
    reverse(rute.begin(), rute.end());

    totalJarak = 0; totalWaktu = 0;
    for (size_t i = 0; i + 1 < rute.size(); i++)
        for (const auto& e : adjList[rute[i]])
            if (e.tujuan == rute[i+1]) { totalJarak += e.jarak; totalWaktu += e.waktu; break; }

    return rute;
}

//  ALGORITMA DFS TERPANJANG SEDERHANA
void dfsHelper(int curr, int tujuan, vector<int>& path, double bobotNow, bool optJarak,
               vector<int>& best, double& maxBobot, vector<bool>& vis) {
    vis[curr] = true;
    path.push_back(curr);
    if (curr == tujuan) {
        if (bobotNow > maxBobot) { maxBobot = bobotNow; best = path; }
    } else {
        for (const auto& e : adjList[curr])
            if (!vis[e.tujuan])
                dfsHelper(e.tujuan, tujuan, path, bobotNow + (optJarak ? (double)e.jarak : e.waktu),
                          optJarak, best, maxBobot, vis);
    }
    path.pop_back();
    vis[curr] = false;
}

vector<int> hitungDFS(int asal, int tujuan, bool optJarak, int& totalJarak, double& totalWaktu) {
    vector<int> path, best;
    double maxBobot = -1;
    vector<bool> vis(V, false);
    dfsHelper(asal, tujuan, path, 0, optJarak, best, maxBobot, vis);
    totalJarak = 0; totalWaktu = 0;
    for (size_t i = 0; i + 1 < best.size(); i++)
        for (const auto& e : adjList[best[i]])
            if (e.tujuan == best[i+1]) { totalJarak += e.jarak; totalWaktu += e.waktu; break; }
    return best;
}

bool edgeInPath(const vector<int>& path, int u, int v) {
    for (size_t i = 0; i + 1 < path.size(); i++)
        if ((path[i]==u && path[i+1]==v) || (path[i]==v && path[i+1]==u)) return true;
    return false;
}

// Escape karakter khusus XML agar SVG valid dan bisa dibuka di browser
string xmlEscape(const string& s) {
    string out;
    out.reserve(s.size());
    for (char c : s) {
        if      (c == '&')  out += "&amp;";
        else if (c == '<')  out += "&lt;";
        else if (c == '>')  out += "&gt;";
        else if (c == '"')  out += "&quot;";
        else if (c == '\'') out += "&apos;";
        else                out += c;
    }
    return out;
}

// Tulis atribut SVG dengan nilai string
void svgAttr(ofstream& f, const string& key, const string& val) {
    f << " " << key << "=\"" << val << "\"";
}
void svgAttr(ofstream& f, const string& key, int val) {
    f << " " << key << "=\"" << val << "\"";
}
void svgAttr(ofstream& f, const string& key, double val) {
    f << " " << key << "=\"" << val << "\"";
}

// Elemen <line>
void svgLine(ofstream& f, int x1, int y1, int x2, int y2,
             const string& stroke, double strokeW,
             const string& dashArray = "", const string& filter = "") {
    f << "<line";
    svgAttr(f, "x1", x1); svgAttr(f, "y1", y1);
    svgAttr(f, "x2", x2); svgAttr(f, "y2", y2);
    svgAttr(f, "stroke", stroke);
    f << " stroke-width=\"" << strokeW << "\"";
    if (!dashArray.empty()) svgAttr(f, "stroke-dasharray", dashArray);
    if (!filter.empty())    svgAttr(f, "filter", filter);
    f << "/>\n";
}

// Elemen <circle>
void svgCircle(ofstream& f, int cx, int cy, int r,
               const string& fill, const string& stroke = "", int strokeW = 1,
               const string& filter = "") {
    f << "<circle";
    svgAttr(f, "cx", cx); svgAttr(f, "cy", cy); svgAttr(f, "r", r);
    svgAttr(f, "fill", fill);
    if (!stroke.empty()) {
        svgAttr(f, "stroke", stroke);
        f << " stroke-width=\"" << strokeW << "\"";
    }
    if (!filter.empty()) svgAttr(f, "filter", filter);
    f << "/>\n";
}

// Elemen <text> — content di-escape otomatis agar XML valid
void svgText(ofstream& f, int x, int y, const string& content,
             const string& fill, int fontSize, const string& anchor = "middle",
             const string& fontWeight = "normal") {
    f << "<text";
    svgAttr(f, "x", x); svgAttr(f, "y", y);
    svgAttr(f, "text-anchor", anchor);
    f << " font-family=\"'Segoe UI',Arial,sans-serif\"";
    f << " font-size=\"" << fontSize << "\"";
    if (fontWeight != "normal") svgAttr(f, "font-weight", fontWeight);
    svgAttr(f, "fill", fill);
    f << ">" << xmlEscape(content) << "</text>\n";
}

// Elemen <rect>
void svgRect(ofstream& f, double x, double y, double w, double h,
             const string& fill, int rx = 0,
             const string& stroke = "", double opacity = 1.0) {
    f << "<rect";
    f << " x=\"" << x << "\" y=\"" << y << "\"";
    f << " width=\"" << w << "\" height=\"" << h << "\"";
    if (rx) svgAttr(f, "rx", rx);
    svgAttr(f, "fill", fill);
    if (!stroke.empty()) svgAttr(f, "stroke", stroke);
    if (opacity < 1.0) f << " opacity=\"" << opacity << "\"";
    f << "/>\n";
}

void generateSVG(int simpulAsal, int simpulTujuan,
                 const vector<int>& ruteTerpendek, int dJarak, double dWaktu,
                 const vector<int>& ruteTerpanjang, int pJarak, double pWaktu,
                 bool optimasiJarak)
{
    ofstream f("graf_kampus.svg");
    if (!f.is_open()) { cerr << "Gagal membuat file grafik!\n"; return; }

    const int W = 1100, H = 750;

    // --- Header & Defs ---
    f << "<?xml version=\"1.0\" encoding=\"UTF-8\"?>\n";
    f << "<svg xmlns=\"http://www.w3.org/2000/svg\"";
    f << " width=\"" << W << "\" height=\"" << H << "\"";
    f << " viewBox=\"0 0 " << W << " " << H << "\">\n";
    f << "<title>Graf Kampus UNMUL</title>\n";

    // Defs: gradient & filter
    f << "<defs>\n";
    // Background gradient
    f << "  <linearGradient id=\"bgGrad\" x1=\"0%\" y1=\"0%\" x2=\"100%\" y2=\"100%\">\n";
    f << "    <stop offset=\"0%\" style=\"stop-color:#0d1117\"/>\n";
    f << "    <stop offset=\"100%\" style=\"stop-color:#161b22\"/>\n";
    f << "  </linearGradient>\n";
    // Node gradients
    f << "  <radialGradient id=\"nodeGrad\" cx=\"35%\" cy=\"30%\">\n";
    f << "    <stop offset=\"0%\" style=\"stop-color:#60a5fa\"/>\n";
    f << "    <stop offset=\"100%\" style=\"stop-color:#1d4ed8\"/>\n";
    f << "  </radialGradient>\n";
    f << "  <radialGradient id=\"rktGrad\" cx=\"35%\" cy=\"30%\">\n";
    f << "    <stop offset=\"0%\" style=\"stop-color:#fde68a\"/>\n";
    f << "    <stop offset=\"100%\" style=\"stop-color:#b45309\"/>\n";
    f << "  </radialGradient>\n";
    f << "  <radialGradient id=\"asalGrad\" cx=\"35%\" cy=\"30%\">\n";
    f << "    <stop offset=\"0%\" style=\"stop-color:#6ee7b7\"/>\n";
    f << "    <stop offset=\"100%\" style=\"stop-color:#047857\"/>\n";
    f << "  </radialGradient>\n";
    f << "  <radialGradient id=\"tujuanGrad\" cx=\"35%\" cy=\"30%\">\n";
    f << "    <stop offset=\"0%\" style=\"stop-color:#fca5a5\"/>\n";
    f << "    <stop offset=\"100%\" style=\"stop-color:#b91c1c\"/>\n";
    f << "  </radialGradient>\n";
    // Glow filters
    f << "  <filter id=\"glowGreen\" x=\"-60%\" y=\"-60%\" width=\"220%\" height=\"220%\">\n";
    f << "    <feGaussianBlur in=\"SourceGraphic\" stdDeviation=\"5\" result=\"blur\"/>\n";
    f << "    <feMerge><feMergeNode in=\"blur\"/><feMergeNode in=\"SourceGraphic\"/></feMerge>\n";
    f << "  </filter>\n";
    f << "  <filter id=\"glowOrange\" x=\"-60%\" y=\"-60%\" width=\"220%\" height=\"220%\">\n";
    f << "    <feGaussianBlur in=\"SourceGraphic\" stdDeviation=\"5\" result=\"blur\"/>\n";
    f << "    <feMerge><feMergeNode in=\"blur\"/><feMergeNode in=\"SourceGraphic\"/></feMerge>\n";
    f << "  </filter>\n";
    f << "  <filter id=\"glowGold\" x=\"-70%\" y=\"-70%\" width=\"240%\" height=\"240%\">\n";
    f << "    <feGaussianBlur in=\"SourceGraphic\" stdDeviation=\"7\" result=\"blur\"/>\n";
    f << "    <feMerge><feMergeNode in=\"blur\"/><feMergeNode in=\"SourceGraphic\"/></feMerge>\n";
    f << "  </filter>\n";
    f << "  <filter id=\"glowNode\" x=\"-50%\" y=\"-50%\" width=\"200%\" height=\"200%\">\n";
    f << "    <feGaussianBlur in=\"SourceGraphic\" stdDeviation=\"3\" result=\"blur\"/>\n";
    f << "    <feMerge><feMergeNode in=\"blur\"/><feMergeNode in=\"SourceGraphic\"/></feMerge>\n";
    f << "  </filter>\n";
    f << "</defs>\n";

    // --- Background ---
    svgRect(f, 0, 0, W, H, "url(#bgGrad)");

    // Grid dekoratif
    for (int gx = 50; gx < W; gx += 65)
        for (int gy = 50; gy < H; gy += 65)
            f << "<circle cx=\"" << gx << "\" cy=\"" << gy
              << "\" r=\"1\" fill=\"#ffffff\" opacity=\"0.035\"/>\n";

    // --- Judul ---
    svgText(f, W/2, 36, "Graf Navigasi Kampus Universitas Mulawarman (UNMUL)",
            "#f0f6fc", 17, "middle", "700");
    svgText(f, W/2, 55, "Kampus Gunung Kelua, Samarinda  |  13 Fakultas + Rektorat  |  Algoritma: Dijkstra dan DFS",
            "#6e7681", 11);

    // --- Buat daftar unique edges ---
    struct UniqueEdge { int u, v, jarak; double waktu; };
    vector<UniqueEdge> edges;
    vector<vector<bool>> printed(V, vector<bool>(V, false));
    for (int u = 0; u < V; u++)
        for (const auto& e : adjList[u])
            if (!printed[u][e.tujuan] && !printed[e.tujuan][u]) {
                edges.push_back({u, e.tujuan, e.jarak, e.waktu});
                printed[u][e.tujuan] = true;
            }

    // --- Gambar Edges ---
    f << "\n<!-- EDGES -->\n";
    for (const auto& e : edges) {
        int x1 = nodesInfo[e.u].x, y1 = nodesInfo[e.u].y;
        int x2 = nodesInfo[e.v].x, y2 = nodesInfo[e.v].y;

        bool isShortest = edgeInPath(ruteTerpendek,  e.u, e.v);
        bool isLongest  = !isShortest && edgeInPath(ruteTerpanjang, e.u, e.v);

        // Garis koneksi
        if (isShortest) {
            svgLine(f, x1, y1, x2, y2, "#10b981", 3.5, "9,4", "url(#glowGreen)");
        } else if (isLongest) {
            svgLine(f, x1, y1, x2, y2, "#f97316", 3.5, "9,4", "url(#glowOrange)");
        } else {
            svgLine(f, x1, y1, x2, y2, "#30363d", 1.5);
        }

        // Label bobot di tengah garis
        double mx = (x1 + x2) / 2.0;
        double my = (y1 + y2) / 2.0;
        string label = to_string(e.jarak) + "m/" + formatWaktu(e.waktu) + "m";
        string bgFill   = isShortest ? "#0d2818" : isLongest ? "#2d1500" : "#161b22";
        string txtColor = isShortest ? "#6ee7b7"  : isLongest ? "#fed7aa"  : "#6e7681";

        svgRect(f, mx - 36, my - 9, 72, 17, bgFill, 4, "", 0.88);
        svgText(f, (int)mx, (int)my + 5, label, txtColor, 9);
    }

    // --- Gambar Nodes ---
    f << "\n<!-- NODES -->\n";
    for (int i = 0; i < V; i++) {
        int x = nodesInfo[i].x, y = nodesInfo[i].y;
        bool isRKT     = (i == 0);
        bool isAsal    = (i == simpulAsal    && i != 0);
        bool isTujuan  = (i == simpulTujuan  && i != 0);
        bool inShort   = find(ruteTerpendek.begin(),  ruteTerpendek.end(),  i) != ruteTerpendek.end();
        bool inLong    = find(ruteTerpanjang.begin(), ruteTerpanjang.end(), i) != ruteTerpanjang.end();

        int    r       = isRKT ? 30 : 22;
        string fill    = isRKT ? "url(#rktGrad)"
                       : isAsal   ? "url(#asalGrad)"
                       : isTujuan ? "url(#tujuanGrad)"
                       : "url(#nodeGrad)";
        string stroke  = isRKT    ? "#fbbf24"
                       : isAsal   ? "#34d399"
                       : isTujuan ? "#f87171"
                       : inShort  ? "#10b981"
                       : inLong   ? "#f97316"
                       : "#4b5563";
        int    sW      = (isRKT || isAsal || isTujuan) ? 3 : (inShort || inLong) ? 2 : 1;
        string filter  = isRKT ? "url(#glowGold)"
                       : (inShort || inLong || isAsal || isTujuan) ? "url(#glowNode)" : "";

        // Outer glow ring untuk node aktif
        if (isRKT || isAsal || isTujuan || inShort || inLong) {
            string glowFill = isRKT ? "#fbbf2428"
                            : isAsal ? "#10b98128"
                            : isTujuan ? "#f8717128"
                            : inShort ? "#10b98118" : "#f9731618";
            svgCircle(f, x, y, r + 9, glowFill);
        }

        // Node utama
        svgCircle(f, x, y, r, fill, stroke, sW, filter);

        // Kode fakultas di dalam lingkaran
        int fz = (nodesInfo[i].kode.size() <= 3) ? 12 : (nodesInfo[i].kode.size() <= 6) ? 10 : 9;
        svgText(f, x, y + 4, nodesInfo[i].kode, "#ffffff", fz, "middle", "700");

        // Label nama di bawah lingkaran
        string labelColor = isRKT    ? "#fde68a"
                          : isAsal   ? "#6ee7b7"
                          : isTujuan ? "#fca5a5"
                          : inShort  ? "#a7f3d0"
                          : inLong   ? "#fed7aa"
                          : "#8b949e";
        svgText(f, x, y + r + 14, nodesInfo[i].nama, labelColor, 9);
    }

    // --- Panel Legenda (kiri bawah) ---
    f << "\n<!-- LEGENDA -->\n";
    int lx = 16, ly = H - 155;
    svgRect(f, lx, ly, 228, 142, "#161b22", 10, "#30363d", 0.94);
    svgText(f, lx + 114, ly + 20, "Keterangan", "#f0f6fc", 11, "middle", "700");

    struct LegItem { string color; string label; };
    vector<LegItem> leg = {
        {"#fbbf24", "Rektorat (Simpul Tengah)"},
        {"#10b981", "Jalur Terpendek (Dijkstra)"},
        {"#f97316", "Jalur Terpanjang (DFS)"},
        {"#34d399", "Simpul Asal"},
        {"#f87171", "Simpul Tujuan"},
        {"#60a5fa", "Fakultas Lainnya"},
    };
    for (size_t li = 0; li < leg.size(); li++) {
        int iy = ly + 36 + (int)li * 17;
        svgCircle(f, lx + 16, iy, 6, leg[li].color);
        svgText(f, lx + 28, iy + 4, leg[li].label, "#c9d1d9", 10, "start");
    }

    // --- Panel Info Rute (kanan bawah) ---
    f << "\n<!-- INFO PANEL -->\n";
    int px = W - 300, py = H - 235;
    svgRect(f, px, py, 285, 225, "#161b22", 10, "#30363d", 0.94);
    svgText(f, px + 142, py + 20, "Hasil Analisis Rute", "#f0f6fc", 12, "middle", "700");
    // Separator
    f << "<line x1=\"" << px+10 << "\" y1=\"" << py+28
      << "\" x2=\"" << px+275 << "\" y2=\"" << py+28
      << "\" stroke=\"#30363d\" stroke-width=\"1\"/>\n";

    auto panelRow = [&](int row, const string& lbl, const string& val, const string& vc) {
        int ty = py + 48 + row * 18;
        svgText(f, px + 12, ty, lbl, "#8b949e", 10, "start");
        svgText(f, px + 273, ty, val, vc, 10, "end", "600");
    };

    panelRow(0, "Optimasi :", optimasiJarak ? "Jarak (meter)" : "Waktu (menit)", "#a78bfa");
    panelRow(1, "Asal :", nodesInfo[simpulAsal].kode + " - " + nodesInfo[simpulAsal].nama, "#6ee7b7");
    panelRow(2, "Tujuan :", nodesInfo[simpulTujuan].kode + " - " + nodesInfo[simpulTujuan].nama, "#f87171");

    // Divider
    int dy1 = py + 48 + 3 * 18 + 4;
    f << "<line x1=\"" << px+10 << "\" y1=\"" << dy1
      << "\" x2=\"" << px+275 << "\" y2=\"" << dy1
      << "\" stroke=\"#21262d\" stroke-width=\"1\"/>\n";

    // Shortest path info
    svgText(f, px + 12, py + 118, "Terpendek (Dijkstra)", "#10b981", 10, "start", "700");
    string sRoute = "";
    for (size_t i = 0; i < ruteTerpendek.size(); i++) {
        sRoute += nodesInfo[ruteTerpendek[i]].kode;
        if (i + 1 < ruteTerpendek.size()) sRoute += " - ";
    }
    if (sRoute.size() > 36) sRoute = sRoute.substr(0, 34) + "..";
    svgText(f, px + 12, py + 133, sRoute, "#6ee7b7", 9, "start");
    svgText(f, px + 12, py + 147, to_string(dJarak) + " m  |  " + formatWaktu(dWaktu) + " menit", "#8b949e", 9, "start");

    // Longest path info
    svgText(f, px + 12, py + 164, "Terpanjang (DFS Backtracking)", "#f97316", 10, "start", "700");
    svgText(f, px + 12, py + 175, "(Simple Path tanpa siklus)", "#8b949e", 8, "start");
    string lRoute = "";
    for (size_t i = 0; i < ruteTerpanjang.size(); i++) {
        lRoute += nodesInfo[ruteTerpanjang[i]].kode;
        if (i + 1 < ruteTerpanjang.size()) lRoute += " - ";
    }
    
    string lRoute1 = lRoute;
    string lRoute2 = "";
    if (lRoute.size() > 36) {
        size_t splitPos = lRoute.rfind(" - ", 36);
        if (splitPos != string::npos) {
            lRoute1 = lRoute.substr(0, splitPos) + " -";
            lRoute2 = lRoute.substr(splitPos + 3);
        } else {
            lRoute1 = lRoute.substr(0, 36);
            lRoute2 = lRoute.substr(36);
        }
    }
    
    svgText(f, px + 12, py + 189, lRoute1, "#fed7aa", 9, "start");
    if (!lRoute2.empty()) {
        svgText(f, px + 12, py + 201, lRoute2, "#fed7aa", 9, "start");
        svgText(f, px + 12, py + 215, to_string(pJarak) + " m  |  " + formatWaktu(pWaktu) + " menit", "#8b949e", 9, "start");
    } else {
        svgText(f, px + 12, py + 203, to_string(pJarak) + " m  |  " + formatWaktu(pWaktu) + " menit", "#8b949e", 9, "start");
    }

    // --- Footer ---
    svgText(f, W/2, H - 8,
            "Generated by Aplikasi C++ Navigasi Kampus UNMUL | Dijkstra + DFS Backtracking",
            "#484f58", 9);

    f << "</svg>\n";
    f.close();
}

//  TAMPIL DAFTAR SIMPUL
void tampilDaftarFakultas() {
    cout << "\n";
    garis(72);
    cout << centerText("DAFTAR SIMPUL KAMPUS UNMUL", 72) << endl;
    garis(72);
    cout << "| " << left << setw(4) << "No"
         << "| " << setw(8)  << "Kode"
         << "| " << setw(55) << "Nama Fakultas / Unit" << "|\n";
    garis(72);
    for (int i = 0; i < V; i++) {
        cout << "| " << left << setw(4) << i
             << "| " << setw(8)  << nodesInfo[i].kode
             << "| " << setw(55) << nodesInfo[i].nama << "|\n";
    }
    garis(72);
    cout << "\n";
}

void cetakDetailRute(const vector<int>& rute, bool optimasiJarak) {
    if (rute.empty()) return;
    cout << "   Rute  : ";
    cout << nodesInfo[rute[0]].kode;
    for (size_t i = 0; i < rute.size() - 1; ++i) {
        int u = rute[i];
        int v = rute[i + 1];
        double weight = 0;
        for (const auto& e : adjList[u]) {
            if (e.tujuan == v) {
                weight = optimasiJarak ? (double)e.jarak : e.waktu;
                break;
            }
        }
        if (optimasiJarak) {
            cout << " --(" << (int)weight << "m)--> ";
        } else {
            cout << " --(" << formatWaktu(weight) << "min)--> ";
        }
        cout << nodesInfo[v].kode;
    }
    cout << "\n";
}

int main() {
    inisialisasiGraf();

    int simpulAsal = 0, simpulTujuan = 3;
    bool optimasiJarak = true;

    while (true) {
#ifdef _WIN32
        system("cls");
#else
        system("clear");
#endif
        cout << "=================================================================\n";
        cout << centerText("GENERATOR GAMBAR SVG - NAVIGASI KAMPUS UNMUL", 65) << "\n";
        cout << "=================================================================\n";

        tampilDaftarFakultas();

        cout << "Pengaturan Saat Ini:\n";
        cout << "  * Simpul Asal   : [" << simpulAsal   << "] "
             << nodesInfo[simpulAsal].kode   << " - " << nodesInfo[simpulAsal].nama   << "\n";
        cout << "  * Simpul Tujuan : [" << simpulTujuan << "] "
             << nodesInfo[simpulTujuan].kode << " - " << nodesInfo[simpulTujuan].nama << "\n";
        cout << "  * Optimasi      : "
             << (optimasiJarak ? "Jarak (meter)" : "Waktu (menit)") << "\n\n";

        cout << "Menu:\n";
        cout << "  [1] Ubah Simpul Asal\n";
        cout << "  [2] Ubah Simpul Tujuan\n";
        cout << "  [3] Optimasi (Jarak / Waktu)\n";
        cout << "  [4] Hitung Rute & Ekspor Gambar -> graf_kampus.svg\n";
        cout << "  [5] Keluar\n\n";
        cout << "Pilihan [1-5]: ";

        int pilihan;
        if (!(cin >> pilihan)) {
            cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        if (pilihan == 5) { cout << "\nSelesai.\n"; break; }

        if (pilihan == 1) {
            cout << "Masukkan indeks asal [0-" << V-1 << "]: ";
            int idx;
            if (cin >> idx && idx >= 0 && idx < V) simpulAsal = idx;
            else { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); }
        }
        else if (pilihan == 2) {
            cout << "Masukkan indeks tujuan [0-" << V-1 << "]: ";
            int idx;
            if (cin >> idx && idx >= 0 && idx < V) {
                if (idx == simpulAsal) cout << "Error: Tujuan tidak boleh sama dengan asal!\n";
                else simpulTujuan = idx;
            } else { cin.clear(); cin.ignore(numeric_limits<streamsize>::max(), '\n'); }
        }
        else if (pilihan == 3) {
            optimasiJarak = !optimasiJarak;
        }
        else if (pilihan == 4) {
            int dJarak = 0; double dWaktu = 0;
            int pJarak = 0; double pWaktu = 0;

            cout << "\nMenghitung rute...\n";
            vector<int> ruteTerpendek = hitungDijkstra(simpulAsal, simpulTujuan,
                                                        optimasiJarak, dJarak, dWaktu);
            vector<int> ruteTerpanjang = hitungDFS(simpulAsal, simpulTujuan,
                                                   optimasiJarak, pJarak, pWaktu);

            garis(65);
            cout << centerText("HASIL ANALISIS RUTE", 65) << "\n";
            garis(65);

            cout << "Optimasi: " << (optimasiJarak ? "JARAK (meter)" : "WAKTU (menit)") << "\n\n";
            cout << "1. JALUR TERPENDEK (DIJKSTRA):\n";
            if (!ruteTerpendek.empty()) {
                cetakDetailRute(ruteTerpendek, optimasiJarak);
                cout << "   Jarak : " << dJarak << " m | Waktu : " << formatWaktu(dWaktu) << " menit\n";
            } else cout << "   Jalur tidak ditemukan.\n";

            cout << "\n2. JALUR TERPANJANG (DFS BACKTRACKING):\n";
            cout << "   * Catatan: Algoritma ini mencari Simple Path (tanpa mengunjungi simpul yang sama dua kali).\n";
            if (!ruteTerpanjang.empty()) {
                cetakDetailRute(ruteTerpanjang, optimasiJarak);
                cout << "   Jarak : " << pJarak << " m | Waktu : " << formatWaktu(pWaktu) << " menit\n";
            } else cout << "   Jalur tidak ditemukan.\n";

            garis(65);

            cout << "\nMengekspor gambar SVG...\n";
            generateSVG(simpulAsal, simpulTujuan,
                        ruteTerpendek, dJarak, dWaktu,
                        ruteTerpanjang, pJarak, pWaktu,
                        optimasiJarak);
            cout << "Berhasil! Buka 'graf_kampus.svg' di browser untuk melihat gambar.\n\n";
            cout << "Tekan Enter untuk kembali...";
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cin.get();
        }
    }

    return 0;
}
