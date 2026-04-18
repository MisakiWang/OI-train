#include <bits/stdc++.h>
#define int long long
using namespace std;

int y, z, p, T, K, x, q;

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

int exgcd(int a, int b, int &x, int &y)
{
    if (!b)
    {
        x = 1, y = 0;
        return a;
    }
    int gcd = exgcd(b, a % b, y, x);
    y -= a / b * x;
    return gcd;
}

int BSGS(int a, int b, int p)
{
    map<int, int> mp;
    int k = ceil(sqrt(p));
    for (int i = 1; i <= k; i++)
    {
        int o = b * fpow(a, i, p) % p;
        mp[o] = i;
    }
    for (int i = 1; i <= k; i++)
    {
        int o = fpow(a, i * k, p);
        if (mp[o])
            return i * k - mp[o];
    }
    return -1;
}

signed main()
{
    scanf("%lld%lld", &T, &K);
    while (T--)
    {
        scanf("%lld%lld%lld", &q, &z, &p);
        if (K == 1)
            printf("%lld\n", fpow(q, z, p));
        if (K == 2)
        {
            int gcd = exgcd(q, p, x, y);
            if (z % gcd)
                printf("Orz, I cannot find x!\n");
            else
            {
                int P = p / gcd;
                int ans = x * z / gcd;
                printf("%lld\n", (ans % P + P) % P);
            }
        }
        if (K == 3)
        {
            if (q % p == z % p)
            {
                printf("1\n");
                continue;
            }
            if (q % p == 0)
            {
                printf("Orz, I cannot find x!\n");
                continue;
            }
            int ans = BSGS(q, z, p);
            if (ans == -1)
                printf("Orz, I cannot find x!\n");
            else
                printf("%lld\n", (ans % p + p) % p);
        }
    }
}