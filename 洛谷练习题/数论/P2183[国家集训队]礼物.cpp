#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 1e6 + 6;
int n, m, p, ai[N], pi[N], ans = 1, w[N];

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

int mul(int x, int y, int p)
{
    int res = 0;
    while (y)
    {
        if (y & 1)
            res = (res + x) % p;
        y >>= 1;
        x = (x + x) % p;
    }
    return (res % p + p) % p;
}

int inv(int a, int b)
{
    int x, y;
    exgcd(a, b, x, y);
    return (x % b + b) % b;
}

int calc(int x, int p, int P)
{
    if (!x)
        return 1;
    int s = 1;
    for (int i = 1; i <= P; i++)
        if (i % p)
            s = s * i % P;
    s = Pow(s, x / P, P);
    for (int i = x / P * P; i <= x; i++)
        if (i % p)
            s = i % P * s % P;
    return s * calc(x / p, p, P) % P;
}

int mullucas(int x, int y, int p, int P)
{
    int cnt = 0;
    for (int i = x; i; i /= p)
        cnt += i / p;
    for (int i = y; i; i /= p)
        cnt -= i / p;
    for (int i = x - y; i; i /= p)
        cnt -= i / p;
    return Pow(p, cnt, P) % P * calc(x, p, P) % P * inv(calc(y, p, P), P) % P * inv(calc(x - y, p, P), P) % P;
}

int excrt(int o)
{
    int M = pi[1], ans = ai[1];
    for (int i = 2; i <= o; i++)
    {
        int a = M, b = pi[i], x, y, c = (ai[i] - ans % b + b) % b;
        int gcd = exgcd(a, b, x, y), bg = b / gcd;
        if (c % gcd)
            return -1;
        x = (mul(x, c / gcd, bg) % bg + bg) % bg;
        ans += x * M;
        M *= bg;
        ans = (ans % M + M) % M;
    }
    return (ans % M + M) % M;
}

int exlucas(int x, int y, int p)
{
    int cnt = 0;
    for (int i = 2; i * i <= p; i++)
    {
        if (p % i == 0)
        {
            pi[++cnt] = 1;
            while (p % i == 0)
                pi[cnt] *= i, p /= i;
            ai[cnt] = mullucas(x, y, i, pi[cnt]);
        }
    }
    if (p > 1)
        pi[++cnt] = p, ai[cnt] = mullucas(x, y, p, p);
    return excrt(cnt);
}

signed main()
{
    p = read(), n = read(), m = read();
    int sum = 0;
    for (int i = 1; i <= m; i++)
        w[i] = read(), sum += w[i];
    if (sum > n)
        return printf("Impossible"), 0;
    for (int i = 1; i <= m; i++)
    {
        n -= w[i - 1];
        ans = (ans * exlucas(n, w[i], p) % p + p) % p;
    }
    return printf("%lld", ans), 0;
}