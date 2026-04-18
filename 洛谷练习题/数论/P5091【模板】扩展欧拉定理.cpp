#include <bits/stdc++.h>
#define int long long
using namespace std;

int a, b, m, phi, tmp;
bool fg;

inline int read()
{
    int X = 0, w = 0;
    char ch = 0;
    while (!isdigit(ch))
    {
        w |= ch == '-', ch = getchar();
    }
    while (isdigit(ch))
        X = (X << 3) + (X << 1) + (ch ^ 48), ch = getchar();
    return w ? -X : X;
}

inline int bread()
{
    int X = 0, w = 0;
    char ch = 0;
    while (!isdigit(ch))
    {
        w |= ch == '-', ch = getchar();
    }
    while (isdigit(ch))
    {
        X = (X << 3) + (X << 1) + (ch ^ 48), ch = getchar();
        if (X >= phi)
            fg = 1;
        X = (X % phi + phi) % phi;
    }
    return w ? -X : X;
}

int gcd(int a, int b)
{
    while (b)
    {
        int c = a;
        a = b, b = c % b;
    }
    return a;
}

int Pow(int x, int y, int p)
{
    int res = 1;
    while (y)
    {
        if (y & 1)
            res = res * x % p;
        y >>= 1;
        x = x * x % p;
    }
    return (res % p + p) % p;
}

signed main()
{
    a = read(), m = read();
    tmp = phi = m;
    for (int i = 2; i * i <= m; i++)
    {
        if (tmp % i == 0)
        {
            phi -= phi / i;
            while (tmp % i == 0)
                tmp /= i;
        }
    }
    if (tmp > 1)
        phi -= phi / tmp;
    b = bread();
    int x = gcd(a, m);
    if (x == 1)
        return printf("%lld", Pow(a, b, m)), 0;
    if (fg)
        b += phi;
    return printf("%lld", Pow(a, b, m)), 0;
}