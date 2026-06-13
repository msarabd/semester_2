#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

int fibonacci(vector<int>& arr, int x){
    int fk = 1;
    int fk_1 = 1;
    int fk_2 = 0;
    int offset = -1;
    int n = arr.size();
    int i;

    while (fk < n){
        fk_2 = fk_1;
        fk_1 = fk;
        fk = fk_1 + fk_2;
    }
    
    while (fk > 1){
        i = min(offset + fk_2, n - 1);
        if (arr[i] == x){
            return i;
            
        } else if (arr[i] < x){
            fk = fk_1;
            fk_1 = fk_2;
            fk_2 = fk - fk_1;
            offset = i;
            
        } else {
            fk = fk_2;
            fk_1 -= fk_2;
            fk_2 = fk - fk_1;
        }
    }

    if (fk_1 == 1 and arr[offset + 1] == x){
        return offset + 1;
    }

    return -1;
}

int main(){
    int n;
    int target;
    int keluaran;
    
    cout << "== PROGRAM FIBONACCI SEARCHING ==\n";
    cout << "Masukkan panjang data: ";
    cin >> n;

    vector<int> data(n);
    for (int i = 0; i < n; i++){
        cout << "Masukkan angka ke-" << i+1 << ": ";
        cin >> data[i];
    }
    
    sort(data.begin(), data.end());
    cout << "\nData yang dimasukkan: ";

    for (int i = 0; i < n; i++){
        cout << data[i] << " ";
    }

    cout << "\nMasukkan angka yang ingin dicari: ";
    cin >> target;
    keluaran = fibonacci(data, target);

    if (keluaran == -1){
        cout << "(Data tidak ditemukan)" << endl;
    } else {     
        cout << "(Data ditemukan pada indeks ke-" << keluaran << ")" << endl;
    }

    return 0;
}