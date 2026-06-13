#include <iostream>
#include <cstdlib>
#include <iomanip>
#include <limits>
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

void unGraph(bool matriks[][panjangBidang], char* vertex, int n){
    system("cls");
    cout << "======== undirected nonweight graph ========" << endl;
    cout << "(punya relasi -> 1, tidak punya relasi -> 0)" << endl << endl;

    int a = 1;
    for (int i = 0; i < n - 1; i++){
        for (int j = i + 1; j < n; j++){
            cout << a << ") (" << vertex[i] << "," << vertex[j] << "): ";
            cin >> matriks[i][j];
            matriks[j][i] = matriks[i][j];
            a++;
        }
    }
    cout << endl;
    
    for (int i = 0; i <= n; i++){
        for (int j = 0; j <= n; j++){
            if (j == 0 && i == 0){
                cout << "  ";
                continue;
            }
            if (i == 0){
                cout << vertex[j - 1] << " ";
                continue;
            } 
            if (j == 0){
                cout << vertex[i - 1] << " ";
                continue;    
            }
            cout << matriks[i - 1][j - 1] << " ";;
        }
        cout << endl;
    }
    cout << endl;

    int b = 1;
    for (int i = 0; i < n - 1; i++){
        for (int j = i + 1; j < n; j++){
            if (matriks[i][j] == 1){
                cout << b << ") Vertex " << vertex[i] << " punya relasi dengan vertex " << vertex[j] << endl;
            } else if (matriks[i][j] == 0){
                cout << b << ") Vertex " << vertex[i] << " tidak punya relasi dengan vertex " << vertex[j] << endl;
            }
            b++;
        }
    }
    cout << endl;
    enterKembali();
}

void uwGraph(int matriks[][panjangBidang], char* vertex, int n){
    system("cls");
    cout << "============= undirected weight graph =============" << endl;
    cout << "(punya bobot -> >0, tidak punya relasi/bobot -> 999)" << endl << endl;
    
    int a = 1;
    for (int i = 0; i < n - 1; i++){
        for (int j = i + 1; j < n; j++){
            cout << a << ") (" << vertex[i] << "," << vertex[j] << "): ";
            cin >> matriks[i][j];
            matriks[j][i] = matriks[i][j];
            a++;
        }
    }
    cout << endl;

    for (int i = 0; i <= n; i++){
        for (int j = 0; j <= n; j++){
            if (j == 0 && i == 0){
                cout << setw(4) << " ";
                continue;
            }
            if (i == 0){
                cout << vertex[j - 1] << "    ";
                continue;
            } 
            if (j == 0){
                cout << vertex[i - 1] << " ";
                continue;    
            }
            cout << setw(4) << matriks[i - 1][j - 1] << " ";
        }
        cout << endl;
    }
    cout << endl;

    int b = 1;
    for (int i = 0; i < n - 1; i++){
        for (int j = i + 1; j < n; j++){
            if (matriks[i][j] == 0 || matriks[i][j] == 999){
                cout << b << ") Vertex " << vertex[i] << " tidak punya relasi dengan vertex " << vertex[j] << endl;
            } else if (matriks[i][j] > 0){
                cout << b << ") Vertex " << vertex[i] << " punya relasi dengan vertex " << vertex[j] << " dengan bobot " << matriks[i][j] << endl;
            }
            b++;
        }
    }
    cout << endl;
    enterKembali();
}

void dnGraph(bool matriks[][panjangBidang], char* vertex, int n){
    system("cls");
    cout << "========= directed nonweight graph =========" << endl;
    cout << "(punya relasi -> 1, tidak punya relasi -> 0)" << endl << endl;

    int a = 1;
    for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){
            if (j == i){
                continue;
            }
            cout << a << ") <" << vertex[i] << "," << vertex[j] << ">: ";
            cin >> matriks[i][j];
            a++;
        }
    }
    cout << endl;

    for (int i = 0; i <= n; i++){
        for (int j = 0; j <= n; j++){
            if (j == 0 && i == 0){
                cout << "  ";
                continue;
            }
            if (i == 0){
                cout << vertex[j - 1] << " ";
                continue;
            } 
            if (j == 0){
                cout << vertex[i - 1] << " ";
                continue;    
            }
            cout << matriks[i - 1][j - 1] << " ";;
        }
        cout << endl;
    }
    cout << endl;

    int b = 1;
    for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){
            if (j == i){
                continue;
            }
            if (matriks[i][j] == 1){
                cout << b << ") Vertex " << vertex[i] << " punya relasi dengan vertex " << vertex[j] << endl;
            } else if (matriks[i][j] == 0){
                cout << b << ") Vertex " << vertex[i] << " tidak punya relasi dengan vertex " << vertex[j] << endl;
            }
            b++;
        }
    }
    cout << endl;
    enterKembali();
}

void dwGraph(int matriks[][panjangBidang], char* vertex, int n){
    system("cls");
    cout << "============== directed weight graph ==============" << endl;
    cout << "(punya bobot -> >0, tidak punya relasi/bobot -> 999)" << endl << endl;
    
    int a = 1;
    for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){
            if (j == i){
                continue;
            }
            cout << a << ") <" << vertex[i] << "," << vertex[j] << ">: ";
            cin >> matriks[i][j];
            a++;
        }
    }
    cout << endl;
    
    for (int i = 0; i <= n; i++){
        for (int j = 0; j <= n; j++){
            if (j == 0 && i == 0){
                cout << setw(4) << " ";
                continue;
            }
            if (i == 0){
                cout << vertex[j - 1] << "    ";
                continue;
            } 
            if (j == 0){
                cout << vertex[i - 1] << " ";
                continue;    
            }
            cout << setw(4) << matriks[i - 1][j - 1] << " ";;
        }
        cout << endl;
    }
    cout << endl;

    int b = 1;
    for (int i = 0; i < n; i++){
        for (int j = 0; j < n; j++){
            if (j == i){
                continue;
            }
            if (matriks[i][j] == 0 || matriks[i][j] == 999){
                cout << b << ") Vertex " << vertex[i] << " tidak punya relasi dengan vertex " << vertex[j] << endl;
            } else if (matriks[i][j] > 0){
                cout << b << ") Vertex " << vertex[i] << " punya relasi dengan vertex " << vertex[j] << " dengan bobot " << matriks[i][j] << endl;
            }
            b++;
        }
    }
    cout << endl;
    enterKembali();
}

int main(){
    int pilihan_1;
    char vertex[panjangBidang] = {'A', 'B', 'C', 'D', 'E', 'F'};
    bool matriks_nonweight[panjangBidang][panjangBidang] = {
        {0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0}
    };
    int matriks_weight[panjangBidang][panjangBidang] = {
        {0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0},
        {0, 0, 0, 0, 0, 0}
    };

    string header_judul = R"(=========================================
|           Adjacency Matriks           |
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
        cin >> pilihan_1;

        switch (pilihan_1){
            case 0:
                break;
            case 1:
                unGraph(matriks_nonweight, vertex, panjangBidang);
                break;
            case 2:
                uwGraph(matriks_weight, vertex, panjangBidang);
                break;
            case 3:
                dnGraph(matriks_nonweight, vertex, panjangBidang);
                break;
            case 4:
                dwGraph(matriks_weight, vertex, panjangBidang);
                break;
            default:
                cout << "(Input tidak valid,, ketuk enter untuk kembali)";
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                cin.get();
        }
    }

    cin.get();
    return 0;
}