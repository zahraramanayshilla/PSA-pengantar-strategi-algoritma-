#include <iostream>
using namespace std;

int main()
{
    int n;

    cout << "Masukkan jumlah data: ";
    cin >> n;

    int A[n];

    for (int i = 0; i < n; i++)
    {
        cout << "Data ke-" << i + 1 << ": ";
        cin >> A[i];
    }

    int maks = A[0];

    for (int i = 1; i < n; i++)
    {
        if (A[i] > maks)
        {
            maks = A[i];
        }
    }

    cout << "Bilangan terbesar adalah: " << maks << endl;

    return 0;
}