#include <iostream>
using namespace std;

int main()
{
    string teks, pola;
    cout << "Masukkan teks: ";
    cin >> teks;
    cout << "Masukkan pola: ";
    cin >> pola;

    int n = teks.length();
    int m = pola.length();

    for (int i = 0; i <= n - m; i++)
    {
        int j;
        for (j = 0; j < m; j++)
        {
            if (teks[i + j] != pola[j])
                break;
        }
        if (j == m)
        {
            cout << "Pola ditemukan di index " << i << endl;
        }
    }

    return 0;
}