#include <bits/stdc++.h>
#define int long long
using namespace std;

int n, m, T, p, a[100001];

int inv(int x, int y, int p)
{
    int ans = 1;
    while (y)
    {
        if (y & 1)
            ans = ans * x % p;
        x = x * x % p;
        y >>= 1;
    }
    return ans;
}

int C(int x, int y, int p)
{
    if (x > y)
        return 0;
    return (a[y] * inv(a[x], p - 2, p)) % p * inv(a[y - x], p - 2, p) % p;
}

int lucas(int x, int y, int p)
{
    if (!y)
        return 1;
    return lucas(x / p, y / p, p) * C(x % p, y % p, p) % p;
}

signed main()
{
    scanf("%lld", &T);
    while (T--)
    {
        scanf("%lld%lld%lld", &n, &m, &p);
        a[0] = 1;
        for (int i = 1; i <= p; i++)
            a[i] = a[i - 1] * i % p;
        printf("%lld\n", lucas(n, n + m, p));
    }
    return 0;
}