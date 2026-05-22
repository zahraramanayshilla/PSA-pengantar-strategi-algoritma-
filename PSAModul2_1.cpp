#include <iostream>
using namespace std;

// Fungsi mencari nilai terbesar
int cariTerbesar(int arr[], int n)
{
    int max = arr[0];
    for (int i = 1; i < n; i++)
    {
        if (arr[i] > max)
        {
            max = arr[i];
        }
    }
    return max;
}

// Sequential Search
void sequentialSearch(int arr[], int n, int key)
{
    int posisi = -1;
    for (int i = 0; i < n; i++)
    {
        if (arr[i] == key)
        {
            posisi = i;
            break;
        }
    }

    if (posisi != -1)
        cout << "Data " << key << " ditemukan pada indeks ke-" << posisi << endl;
    else
        cout << "Data tidak ditemukan" << endl;
}

// Bubble Sort
void bubbleSort(int arr[], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (arr[j] > arr[j + 1])
            {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

int main()
{
    int arr[] = {5, 3, 7, 9, 2, 3, 6, 4, 3, 1};
    int n = sizeof(arr) / sizeof(arr[0]);

    cout << "=== PRAKTIKUM PSA 2: STRATEGI BRUTE FORCE ===\n\n";

    // 1. Bilangan Terbesar
    cout << "1. BILANGAN TERBESAR\n";
    cout << "Bilangan terbesar dalam array adalah: " << cariTerbesar(arr, n) << endl;

    // 2. Sequential Search
    cout << "\n2. SEQUENTIAL SEARCH\n";
    sequentialSearch(arr, n, 9);

    // 3. Bubble Sort
    cout << "\n3. BUBBLE SORT (PENGURUTAN)\n";

    cout << "Data sebelum diurutkan: ";
    for (int i = 0; i < n; i++)
    {
        cout << arr[i] << " ";
    }

    bubbleSort(arr, n);

    cout << "\nData setelah diurutkan: ";
    for (int i = 0; i < n; i++)
    {
        cout << arr[i] << " ";
    }

    cout << endl;

    return 0;
}