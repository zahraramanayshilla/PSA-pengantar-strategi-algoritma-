#include <iostream>
using namespace std;

void merge(int A[], int kiri, int tengah, int kanan)
{
    int i = kiri, j = tengah + 1, k = 0;
    int temp[100];

    while (i <= tengah && j <= kanan)
    {
        if (A[i] < A[j])
            temp[k++] = A[i++];
        else
            temp[k++] = A[j++];
    }

    while (i <= tengah)
        temp[k++] = A[i++];

    while (j <= kanan)
        temp[k++] = A[j++];

    for (int x = 0; x < k; x++)
        A[kiri + x] = temp[x];
}

void mergeSort(int A[], int kiri, int kanan)
{
    if (kiri < kanan)
    {
        int tengah = (kiri + kanan) / 2;

        mergeSort(A, kiri, tengah);
        mergeSort(A, tengah + 1, kanan);
        merge(A, kiri, tengah, kanan);
    }
}

int main()
{
    int A[100], n;

    cout << "Masukkan jumlah data: ";
    cin >> n;

    cout << "Masukkan data:\n";
    for (int i = 0; i < n; i++)
    {
        cin >> A[i];
    }

    cout << "Sebelum sorting: ";
    for (int i = 0; i < n; i++)
        cout << A[i] << " ";

    mergeSort(A, 0, n - 1);

    cout << "\nSetelah sorting (Merge Sort): ";
    for (int i = 0; i < n; i++)
        cout << A[i] << " ";

    return 0;
}