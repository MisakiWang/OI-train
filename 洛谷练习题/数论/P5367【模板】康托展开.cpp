#include <bits/stdc++.h>
using namespace std;

const int mod = 998244353;
int n, tr[1000001];
long long ans, f[1000001];

inline void add(int x, int k)
{
    for (; x <= n; x += x & -x)
        tr[x] += k;
}

inline int query(int x)
{
    int t = 0;
    for (; x; x -= x & -x)
        t += tr[x];
    return t;
}

int main()
{
    scanf("%d", &n);
    f[0] = 1;
    for (int i = 1; i <= n; i++)
    {
        f[i] = f[i - 1] * i % mod;
        add(i, 1);
    }
    for (int i = 1, x; i <= n; i++)
    {
        scanf("%d", &x);
        ans = (ans + (query(x) - 1) * f[n - i]) % mod;
        add(x, -1);
    }
    printf("%lld", ans + 1);
    return 0;
}