#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 2e5 + 5;
int T, n, k, a[N], b[N];

void solve()
{
    scanf("%lld%lld", &n, &k);
    for (int i = 1; i <= n; i++)
        scanf("%lld", &a[i]);
    for (int i = 1; i <= n; i++)
        scanf("%lld", &b[i]);
}

signed main()
{
    scanf("%lld", &T);
    while (T--)
        solve();
}