#include <iostream>
using namespace std;

int main()
{
    int n, A;

    cout << "Masukkan jumlah jenis koin: ";
    cin >> n;

    int C[n];

    cout << "Masukkan nilai koin (urut dari terbesar ke terkecil):\n";
    for (int i = 0; i < n; i++)
    {
        cin >> C[i];
    }

    cout << "Masukkan jumlah uang: ";
    cin >> A;

    int S[100]; // hasil koin
    int index = 0;
    int total = 0;

    for (int i = 0; i < n; i++)
    {
        int x = C[i];

        if (total + x <= A)
        {
            while (total + x <= A)
            {
                S[index++] = x;
                total += x;
            }
        }
    }

    if (total == A)
    {
        cout << "Kombinasi koin:\n";
        for (int i = 0; i < index; i++)
        {
            cout << S[i] << " ";
        }
    }
    else
    {
        cout << "Tidak ada solusi";
    }

    return 0;
}