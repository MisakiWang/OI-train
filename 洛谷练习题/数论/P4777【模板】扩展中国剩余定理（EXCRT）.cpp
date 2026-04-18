#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 1e5 + 5;
int n, a[N], b[N];

int mul(int x, int y, int p)
{
    int res = 0;
    while (y)
    {
        if (y & 1)
            res = (res + x) % p;
        x = (x + x) % p;
        y >>= 1;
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

int excrt()
{
    int M = a[1], ans = b[1];
    for (int i = 2; i <= n; i++)
    {
        int aa = M, bb = a[i], x, y, c = (b[i] - ans % bb + bb) % bb;
        int gcd = exgcd(aa, bb, x, y), bg = bb / gcd;
        if (c % gcd)
            return -1;
        x = (mul(x, c / gcd, bg) % bg + bg) % bg;
        ans += x * M;
        M *= bg;
        ans = (ans % M + M) % M;
    }
    return (ans % M + M) % M;
}

signed main()
{
    scanf("%lld", &n);
    for (int i = 1; i <= n; i++)
        scanf("%lld%lld", &a[i], &b[i]);
    return printf("%lld", excrt()), 0;
}