#include <iostream>
using namespace std;

double eksponen(double basis, double pangkat){
    if (pangkat == 0){
        return 1;

    } else if (pangkat < 0){
        double balik_basis = 1 / basis;
        return balik_basis * eksponen(basis, pangkat + 1);
        
    } else {
        return basis * eksponen(basis, pangkat - 1);
    
    }
}

int main(){
    double a;
    double b;

    cout << "== PROGRAM MENGHITUNG EKSPONEN DENGAN REKURSIF ==" << endl << endl;
    cout << "Masukkan bilangan bulat a (basis): ";
    cin >> a;
    cout << "Masukkan bilangan bulat b (pangkat): ";
    cin >> b;

    if (a == 0 && b <= 0){
        cout << "\nHasil dari " << a << " dipangkatkan " << b << " adalah tidak terdefinisi" << endl;
    } else {
        cout << "\nHasil dari " << a << " dipangkatkan " << b << " adalah " << eksponen(a, b) << endl;
    }
    return 0;
}