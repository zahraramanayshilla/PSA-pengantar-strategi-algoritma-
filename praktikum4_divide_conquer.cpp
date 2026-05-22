#include <cstdlib>
#include <iostream>
using namespace std;

typedef int larik[10];

// ================= INPUT =================
void baca_data(int A[], int n)
{
    for (int i = 0; i < n; i++)
    {
        cout << "Data ke - " << i + 1 << " : ";
        cin >> A[i];
    }
}

// ================= OUTPUT =================
void cetak_data(int A[], int n)
{
    for (int i = 0; i < n; i++)
    {
        cout << A[i] << " ";
    }
    cout << endl;
}

// ================= SWAP =================
void tukar_data(int *a, int *b)
{
    int temp = *a;
    *a = *b;
    *b = temp;
}

// ================= MINIMUM =================
void minimum(int A[], int dari, int n, int *tempat)
{
    int min = A[dari];
    *tempat = dari;

    for (int i = dari + 1; i < n; i++)
    {
        if (A[i] < min)
        {
            min = A[i];
            *tempat = i;
        }
    }
}

// ================= BUBBLE SORT (FIXED) =================
void bubble_sort(int x[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (x[j] > x[j + 1])
            {
                tukar_data(&x[j], &x[j + 1]);
            }
        }
    }
}

// ================= SELECTION SORT =================
void selection_sort(int A[], int n)
{
    int t;
    for (int i = 0; i < n - 1; i++)
    {
        minimum(A, i, n, &t);
        tukar_data(&A[i], &A[t]);
    }
}

// ================= MERGE =================
void merge(larik a, int kiri, int tengah, int kanan)
{
    int i = kiri;
    int j = tengah;
    int k = kiri;
    larik temp;

    while (i <= tengah - 1 && j <= kanan)
    {
        if (a[i] <= a[j])
            temp[k++] = a[i++];
        else
            temp[k++] = a[j++];
    }

    while (i <= tengah - 1)
        temp[k++] = a[i++];

    while (j <= kanan)
        temp[k++] = a[j++];

    for (i = kiri; i <= kanan; i++)
        a[i] = temp[i];
}

// ================= MERGE SORT =================
void merge_sort(larik A, int kiri, int kanan)
{
    if (kiri < kanan)
    {
        int tengah = (kiri + kanan) / 2;
        merge_sort(A, kiri, tengah);
        merge_sort(A, tengah + 1, kanan);
        merge(A, kiri, tengah + 1, kanan);
    }
}

// ================= MAIN =================
int main()
{
    int data[10], n;
    int pilih;

t1:
    cout << "1. Bubble Sort\n2. Selection Sort\n3. Merge Sort\n";
    cout << "Pilihan : ";
    cin >> pilih;

    switch (pilih)
    {
    case 1:
        cout << "BUBBLE SORT\nMasukan jumlah data: ";
        cin >> n;
        baca_data(data, n);
        cout << "Data: ";
        cetak_data(data, n);

        bubble_sort(data, n);

        cout << "Hasil Bubble Sort: ";
        cetak_data(data, n);
        break;

    case 2:
        cout << "SELECTION SORT\nMasukan jumlah data: ";
        cin >> n;
        baca_data(data, n);
        cout << "Data: ";
        cetak_data(data, n);

        selection_sort(data, n);

        cout << "Hasil Selection Sort: ";
        cetak_data(data, n);
        break;

    case 3:
        cout << "MERGE SORT\nMasukan jumlah data: ";
        cin >> n;
        baca_data(data, n);
        cout << "Data: ";
        cetak_data(data, n);

        merge_sort(data, 0, n - 1);

        cout << "Hasil Merge Sort: ";
        cetak_data(data, n);
        break;

    default:
        cout << "Ulangi!\n";
        goto t1;
    }

    return 0;
}