#include <bits/stdc++.h>
using namespace std;
int a[601];
int main()
{
    int n, k, b;
    cin >> n >> k;
    for (int i = 1; i <= n; i++)
    {
        cin >> b;
        a[b]++;
        int sum = 0;
        for (int j = 600; j >= 0; j--)
        {
            sum += a[j];
            if (sum >= max(1.0, floor(i * k / 100)))
            {
                cout << j << " ";
                break;
            }
        }
    }
    return 0;
}