#include <iostream>
#include <cstdlib>
#include <limits>
#include <vector>

using namespace std;

const int panjangBidang = 6;

void tampilkan(string kata){
    cout << kata << endl;
}

void tampilkan(string kata, int a, int b){
    cout << kata << " (" << a << "-" << b << "): ";
}

void enterKembali(){
    cout << "(ketuk enter untuk kembali)";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void unGraph(char* vertex, int n){
    system("cls");
    cout << "======== undirected nonweight graph ========" << endl;
    cout << "(punya relasi -> 1, tidak punya relasi -> 0)" << endl << endl;

    vector<int> adjList[panjangBidang]; 

    int a = 1;
    for (int i = 0; i < n - 1; i++){
        for (int j = i + 1; j < n; j++){
            int relasi;
            cout << a << ") (" << vertex[i] << "," << vertex[j] << "): ";
            cin >> relasi;
            if (relasi == 1) {
                adjList[i].push_back(j);
                adjList[j].push_back(i);
            }
            a++;
        }
    }
    cout << endl;
    
    cout << "Representasi Adjacency List:" << endl;
    for (int i = 0; i < n; i++){
        cout << vertex[i];
        for (size_t j = 0; j < adjList[i].size(); j++){
            cout << " -> [" << vertex[adjList[i][j]] << "]";
        }
        cout << " -> NULL\n";
    }
    cout << endl;

    int b = 1;
    for (int i = 0; i < n; i++){
        for (size_t j = 0; j < adjList[i].size(); j++){
            if (i < adjList[i][j]) {
                cout << b << ") Vertex " << vertex[i] << " punya relasi dengan vertex " << vertex[adjList[i][j]] << endl;
                b++;
            }
        }
    }
    cout << endl;
    enterKembali();
}

void uwGraph(char* vertex, int n){
    system("cls");
    cout << "============= undirected weight graph =============" << endl;
    cout << "(punya bobot -> >0, tidak punya relasi/bobot -> 0)" << endl << endl;
    
    vector<pair<int, int>> adjList[panjangBidang];

    int a = 1;
    for (int i = 0; i < n - 1; i++){
        for (int j = i + 1; j < n; j++){
            int bobot;
            cout << a << ") (" << vertex[i] << "," << vertex[j] << "): ";
            cin >> bobot;
            if (bobot > 0) {
                adjList[i].push_back({j, bobot});
                adjList[j].push_back({i, bobot});
            }
            a++;
        }
    }
    cout << endl;

    cout << "Representasi Adjacency List:" << endl;
    for (int i = 0; i < n; i++){
        cout << vertex[i];
        for (size_t j = 0; j < adjList[i].size(); j++){
            cout << " -> [" << vertex[adjList[i][j].first] << "](bobot:" << adjList[i][j].second << ")";
        }
        cout << " -> NULL\n";
    }
    cout << endl;

    int b = 1;
    for (int i = 0; i < n; i++){
        for (size_t j = 0; j < adjList[i].size(); j++){
            if (i < adjList[i][j].first) {
                cout << b << ") Vertex " << vertex[i] << " punya relasi dengan vertex " << vertex[adjList[i][j].first] << " dengan bobot " << adjList[i][j].second << endl;
                b++;
            }
        }
    }
    cout << endl;
    enterKembali();
}

void dnGraph(char* vertex, int n){
    system("cls");
    cout << "========= directed nonweight graph =========" << endl;
    cout << "(punya relasi -> 1, tidak punya relasi -> 0)" << endl << endl;

    vector<int> adjList[panjangBidang];

    int a = 1;
    for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){
            if (j == i) continue;
            
            int relasi;
            cout << a << ") <" << vertex[i] << "," << vertex[j] << ">: ";
            cin >> relasi;
            if (relasi == 1) {
                adjList[i].push_back(j);
            }
            a++;
        }
    }
    cout << endl;

    cout << "Representasi Adjacency List:" << endl;
    for (int i = 0; i < n; i++){
        cout << vertex[i];
        for (size_t j = 0; j < adjList[i].size(); j++){
            cout << " -> [" << vertex[adjList[i][j]] << "]";
        }
        cout << " -> NULL\n";
    }
    cout << endl;

    int b = 1;
    for (int i = 0; i < n; i++){
        for (size_t j = 0; j < adjList[i].size(); j++){
            cout << b << ") Vertex " << vertex[i] << " punya relasi dengan vertex " << vertex[adjList[i][j]] << endl;
            b++;
        }
    }
    cout << endl;
    enterKembali();
}

void dwGraph(char* vertex, int n){
    system("cls");
    cout << "============== directed weight graph ==============" << endl;
    cout << "(punya bobot -> >0, tidak punya relasi/bobot -> 0)" << endl << endl;
    
    vector<pair<int, int>> adjList[panjangBidang];

    int a = 1;
    for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){
            if (j == i) continue;
            
            int bobot;
            cout << a << ") <" << vertex[i] << "," << vertex[j] << ">: ";
            cin >> bobot;
            if (bobot > 0) {
                adjList[i].push_back({j, bobot});
            }
            a++;
        }
    }
    cout << endl;
    
    cout << "Representasi Adjacency List:" << endl;
    for (int i = 0; i < n; i++){
        cout << vertex[i];
        for (size_t j = 0; j < adjList[i].size(); j++){
            cout << " -> [" << vertex[adjList[i][j].first] << "](bobot:" << adjList[i][j].second << ")";
        }
        cout << " -> NULL\n";
    }
    cout << endl;

    int b = 1;
    for (int i = 0; i < n; i++){
        for (size_t j = 0; j < adjList[i].size(); j++){
            cout << b << ") Vertex " << vertex[i] << " punya relasi dengan vertex " << vertex[adjList[i][j].first] << " dengan bobot " << adjList[i][j].second << endl;
            b++;
        }
    }
    cout << endl;
    enterKembali();
}

int main(){
    int pilihan_1;
    char vertex[panjangBidang] = {'A', 'B', 'C', 'D', 'E', 'F'};

    string header_judul = R"(=========================================
|            Adjacency List             |
=========================================
| 1) Graph tak berarah tak berbobot     |
| 2) Graph tak berarah berbobot         |
| 3) Graph berarah tak berbobot         |
| 4) Graph berarah berbobot             |
| 0) Keluar                             |
=========================================)";

    while (true){
        system("cls");
        tampilkan(header_judul);
        tampilkan("pilihan", 0, 4);
        
        if (!(cin >> pilihan_1)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (pilihan_1){
            case 0:
                return 0;
            case 1:
                unGraph(vertex, panjangBidang);
                break;
            case 2:
                uwGraph(vertex, panjangBidang);
                break;
            case 3:
                dnGraph(vertex, panjangBidang);
                break;
            case 4:
                dwGraph(vertex, panjangBidang);
                break;
            default:
                cout << "(Input tidak valid,, ketuk enter untuk kembali)";
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cin.get();
        }
    }

    return 0;
}