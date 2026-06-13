#include <iostream>
using namespace std;

int main(){
    int bilangan[3];
    int j;
    int bilangan_terbesar;
    int bilangan_lainnya[2];
    bool cek_bil_asli;
    int total_kuadrat;

    cout << "== PROGRAM MENENTUKAN TRIPEL PYTAGORAS ==" << endl << endl;
    for (int i = 0; i < 3; i++){
        cout << "Masukkan bilangan ke-" << i + 1 << ": ";
        cin >> bilangan[i];
    }

    j = 0;
    bilangan_terbesar = bilangan[0];
    for (int i = 1; i < 3; i++){
        if (bilangan[i] >= bilangan_terbesar){
            bilangan_lainnya[j] = bilangan_terbesar;
            bilangan_terbesar = bilangan[i];
            j++;
        } else {
            bilangan_lainnya[j] = bilangan[i];
            j++;
        }
    }

    cek_bil_asli = (bilangan[0] > 0) && (bilangan[1] > 0) && (bilangan[2] > 0);
    total_kuadrat = (bilangan_lainnya[0] * bilangan_lainnya[0]) + (bilangan_lainnya[1] * bilangan_lainnya[1]);
    
    if (cek_bil_asli == true && total_kuadrat == bilangan_terbesar*bilangan_terbesar){
        cout << "\nNilai pytagorasnya adalah " << bilangan_terbesar << " dan ketiga bilangan tersebut merupakan tripel pytagoras" << endl;
    
    } else if (cek_bil_asli == false){
        cout << "\nInput harus berupa bilangan asli" << endl;
    
    } else {
        cout << "\nIni bukanlah tripel pytagoras" << endl;
    }

    return 0;
}