#include <iostream>
using namespace std;

int fibonacci(int* arr, int banyak_data, int x){
    int fk = 1;
    int fk_1 = 1;
    int fk_2 = 0;
    int offset = -1;
    int i;

    while (fk < banyak_data){
        fk_2 = fk_1;
        fk_1 = fk;
        fk = fk_1 + fk_2;
    }
    
    while (fk > 1){
        i = min(offset + fk_2, banyak_data - 1);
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
    int data[8];
    int target;
    int keluaran;
    int banyak_data = sizeof(data) / sizeof(int);
    
    cout << "== PROGRAM FIBONACCI SEARCHING ==\n";
    cout << "Masukkan " << banyak_data << " data yaa!!!" << endl;

    for (int i = 0; i < banyak_data; i++){
        cout << "Masukkan angka ke-" << i+1 << ": ";
        cin >> data[i];
    }
    
    menu()
    cout << "\nData yang dimasukkan: ";

    for (int i = 0; i < banyak_data; i++){
        cout << data[i] << " ";
    }
    
    cout << "\nMasukkan angka yang ingin dicari: ";
    cin >> target;
    keluaran = fibonacci(data, banyak_data, target); // 

    if (keluaran == -1){
        cout << "(Data tidak ditemukan)" << endl;
    } else {     
        cout << "(Data ditemukan pada indeks ke-" << keluaran << ")" << endl;
    }

    return 0;
}