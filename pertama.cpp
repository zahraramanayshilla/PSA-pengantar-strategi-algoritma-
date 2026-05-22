#include <iostream>
using namespace std;

double hitungRataRata(int bilangan[], int jumlah_data) {
    int counter = 0;
    int jumlah = 0;

    while (counter < jumlah_data) {
        jumlah = jumlah + bilangan[counter];
        counter = counter + 1;
    }

    return (double)jumlah / jumlah_data;
}

int main() {
    int data[] = {10, 20, 30, 40, 50};
    int jumlah_data = 5;

    double rata = hitungRataRata(data, jumlah_data);

    cout << "Rata-rata: " << rata << endl;

    return 0;
}

