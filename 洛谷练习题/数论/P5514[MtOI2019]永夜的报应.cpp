#include <bits/stdc++.h>
using namespace std;

int n, a, ans;

int main()
{
    scanf("%d", &n);
    for (int i = 1; i <= n; i++)
    {
        scanf("%d", &a);
        if (i == 1)
            ans = a;
        else
            ans ^= a;
    }
    cout << ans;
}