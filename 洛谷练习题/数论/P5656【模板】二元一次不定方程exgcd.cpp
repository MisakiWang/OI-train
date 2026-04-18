#include <bits/stdc++.h>
#define int long long
using namespace std;

int T, a, b, c, x, y;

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

inline void write(int x)
{
    if (x < 0)
        putchar('-'), x = -x;
    if (x > 9)
        write(x / 10);
    putchar(x % 10 + '0');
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

signed main()
{
    T = read();
    while (T--)
    {
        a = read(), b = read(), c = read();
        int gcd = exgcd(a, b, x, y);
        if (c % gcd != 0)
        {
            printf("-1\n");
            continue;
        }
        x *= c / gcd, y *= c / gcd;
        int p = b / gcd, q = a / gcd, k;
        if (x < 0)
            k = ceil((1.0 - x) / p), x += p * k, y -= q * k;
        else if (x >= 0)
            k = (x - 1) / p, x -= p * k, y += q * k;
        if (y > 0)
        {
            printf("%lld ", (y - 1) / q + 1);
            printf("%lld ", x);
            printf("%lld ", (y - 1) % q + 1);
            printf("%lld ", x + (y - 1) / q * p);
            printf("%lld ", y);
        }
        else
        {
            printf("%lld ", x);
            printf("%lld", y + q * (int)ceil((1.0 - y) / q));
        }
        printf("\n");
    }
    return 0;
}