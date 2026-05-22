#include <iostream>
using namespace std;

// ================= SUBSET =================
void cariSubset(int arr[], int n)
{
    int total = 1 << n;

    for (int i = 0; i < total; i++)
    {
        cout << "{ ";
        for (int j = 0; j < n; j++)
        {
            if (i & (1 << j))
            {
                cout << arr[j] << " ";
            }
        }
        cout << "}\n";
    }
}

// ================= PERMUTASI =================
void swapVal(int &a, int &b)
{
    int temp = a;
    a = b;
    b = temp;
}

void permutasi(int arr[], int l, int r)
{
    if (l == r)
    {
        for (int i = 0; i <= r; i++)
        {
            cout << arr[i] << " ";
        }
        cout << endl;
    }
    else
    {
        for (int i = l; i <= r; i++)
        {
            swapVal(arr[l], arr[i]);
            permutasi(arr, l + 1, r);
            swapVal(arr[l], arr[i]); // backtrack
        }
    }
}

// ================= KNAPSACK =================
void knapsack()
{
    int berat[] = {2, 3, 4};
    int nilai[] = {3, 4, 5};
    int n = 3;
    int kapasitas = 5;

    int maxNilai = 0;

    int total = 1 << n;

    for (int i = 0; i < total; i++)
    {
        int totalBerat = 0;
        int totalNilai = 0;

        for (int j = 0; j < n; j++)
        {
            if (i & (1 << j))
            {
                totalBerat += berat[j];
                totalNilai += nilai[j];
            }
        }

        if (totalBerat <= kapasitas && totalNilai > maxNilai)
        {
            maxNilai = totalNilai;
        }
    }

    cout << "Nilai maksimum: " << maxNilai << endl;
}

// ================= MAIN =================
int main()
{

    cout << "=== PRAKTIKUM PSA 2_2: PENERAPAN BRUTE FORCE ===\n\n";

    // 1. SUBSET
    cout << "1. SUBSET (SEMUA KEMUNGKINAN)\n";
    int arr1[] = {1, 2, 3};
    cariSubset(arr1, 3);

    // 2. PERMUTASI
    cout << "\n2. PERMUTASI\n";
    int arr2[] = {1, 2, 3};
    permutasi(arr2, 0, 2);

    // 3. KNAPSACK
    cout << "\n3. KNAPSACK (BRUTE FORCE)\n";
    knapsack();

    return 0;
}