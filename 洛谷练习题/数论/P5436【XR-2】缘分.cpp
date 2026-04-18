#include <bits/stdc++.h>
using namespace std;

long long T,n;

int main()
{
    cin >> T;
    while (T--)
    {
        cin >> n;
        if (n == 1)
        {
            printf("1\n");
            continue;
        }
        cout << n * (n - 1) << endl;
    }
    return 0;
}