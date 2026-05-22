#include <iostream>
#include <cmath>
using namespace std;

int main()
{
    int x;
    bool prima = true;

    cout << "Masukkan bilangan: ";
    cin >> x;

    if (x < 2)
    {
        prima = false;
    }
    else
    {
        for (int i = 2; i <= sqrt(x); i++)
        {
            if (x % i == 0)
            {
                prima = false;
                break;
            }
        }
    }

    if (prima)
        cout << x << " adalah bilangan prima" << endl;
    else
        cout << x << " bukan bilangan prima" << endl;

    return 0;
}