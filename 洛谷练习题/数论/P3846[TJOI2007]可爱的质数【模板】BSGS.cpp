#include <bits/stdc++.h>
#define int long long
using namespace std;

map<int, int> mp;
int p, b, n;

int fpow(int x, int y, int p)
{
    int res = 1;
    while (y)
    {
        if (y & 1)
            res = res * x % p;
        x = x * x % p, y >>= 1;
    }
    return (res % p + p) % p;
}

signed main()
{
    scanf("%lld%lld%lld", &p, &b, &n);
    int k = ceil(sqrt(p));
    for (int i = 1; i <= k; i++)
    {
        int o = n * fpow(b, i, p) % p;
        mp[o] = i;
    }
    for (int i = 1; i <= k; i++)
    {
        int o = fpow(b, i * k, p);
        if (mp[o])
            return printf("%lld", i * k - mp[o]), 0;
    }
    return printf("no solution"), 0;
}