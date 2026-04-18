#include <bits/stdc++.h>
#define int long long
using namespace std;

int k, m;
map<int, int> mp;

int mul(int x, int y, const int p)
{
    int res = 0;
    while (y)
    {
        if (y & 1)
            res = (res + x) % p;
        x = (x + x) % p, y >>= 1;
    }
    return (res % p + p) % p;
}

signed main()
{
    scanf("%lld%lld", &k, &m);
    k = (k * 9 + 1) % m;
    int num = 1, n = 1;
    int a = 10, p = ceil(sqrt((double)m));
    for (int i = 1; i <= p; i++)
    {
        num = mul(num, a, m), mp[mul(num, k, m)] = i;
    }
    for (int i = 1; i <= p; i++)
    {
        n = mul(n, num, m);
        if (mp[n])
            return printf("%lld", ((mul(i, p, m) - mp[n]) % m + m) % m), 0;
    }
    return 0;
}