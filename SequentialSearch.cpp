#include <iostream>
using namespace std;

int main() {
    int n, x;
    cout << "Jumlah data: ";
    cin >> n;

    int arr[n];
    cout << "Masukkan elemen:\n";
    for(int i = 0; i < n; i++) {
        cin >> arr[i];
    }

    cout << "Cari nilai: ";
    cin >> x;

    int posisi = -1;
    for(int i = 0; i < n; i++) {
        if(arr[i] == x) {
            posisi = i;
            break;
        }
    }

    if(posisi != -1)
        cout << "Ditemukan di index ke-" << posisi << endl;
    else
        cout << "Tidak ditemukan\n";

    return 0;
}