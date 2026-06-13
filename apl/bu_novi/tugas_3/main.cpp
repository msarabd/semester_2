#include <iostream>

using namespace std;

void tampilkanArray(int arr[], int n) {
    for (int i = 0; i < n; i++) {
        cout << arr[i] << " ";
    }
}

// Fungsi untuk mencari nilai maksimal dalam array
int cariMaksimal(int arr[], int n) {
    int maks = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > maks) {
            maks = arr[i];
        }
    }
    return maks;
}

void countingSort(int arr[], int n, int exp) {
    int output[n]; // Array untuk menyimpan hasil sementara
    int count[10] = {0}; // Array untuk menghitung frekuensi (0-9)
    
    // Menghitung frekuensi setiap digit
    for (int i = 0; i < n; i++) {
        count[(arr[i] / exp) % 10]++;
    }
    
    // Mengubah count agar berisi posisi sebenarnya
    for (int i = 1; i < 10; i++) {
        count[i] += count[i - 1];
    }
    
    // Membangun output array
    for (int i = n - 1; i >= 0; i--) {
        output[count[(arr[i] / exp) % 10] - 1] = arr[i];
        count[(arr[i] / exp) % 10]--;
    }
    
    // Menyalin output ke array asli
    for (int i = 0; i < n; i++) {
        arr[i] = output[i];
    }
}

void radixSort(int arr[], int n) {
    // Mencari nilai maksimal untuk mengetahui jumlah digit
    int maks = cariMaksimal(arr, n);
    
    // Melakukan counting sort untuk setiap digit
    for (int exp = 1; maks / exp > 0; exp *= 10) {
        countingSort(arr, n, exp);
    }
}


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

    if (fk_1 == 1 && arr[offset + 1] == x){
        return offset + 1;
    }

    return -1;
}

int main() {

    int target, keluaran;
    int numArray[] = {
        170, 45, 75, 90, 802, 24, 2, 66
    };
    int ukuranArray = sizeof(numArray) / sizeof(numArray[0]);

    cout << "====================================" << endl;
    cout << "  PROGRAM RADIX SORT DAN FIBONACCI " << endl;
    cout << "====================================" << endl;

    cout << "\nArray Sebelum diurutkan: [ ";
    tampilkanArray(numArray, ukuranArray);
    cout << "]";
    radixSort(numArray, ukuranArray);
    
    cout << endl;
    cout << "\nArray Setelah diurutkan: [ ";
    tampilkanArray(numArray, ukuranArray);
    cout << "]";

    // fibo
    cout << "\nMasukkan angka yang ingin dicari: ";

    cin >> target;
    keluaran = fibonacci(numArray, ukuranArray, target);

    if (keluaran == -1){
        cout << "(Data tidak ditemukan)" << endl;
    } else {     
        cout << "(Data ditemukan pada indeks ke-" << keluaran << ")" << endl;
    }

    return 0;
}