#include <bits/stdc++.h>
using namespace std;

int T, n;

void solve()
{
    scanf("%d", &n);
    printf("%d\n", n / 4 + n % 4 / 2);
}

int main()
{
    scanf("%d", &T);
    while (T--)
        solve();
}