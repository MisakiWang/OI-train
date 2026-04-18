#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 1e6 + 6;
int n, m, p, ai[N], pi[N];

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
    int cnt = 1;
    while (y)
    {
        if (y & 1)
            cnt = cnt * x % p;
        x = x * x % p;
        y >>= 1;
    }
    return (cnt % p + p) % p;
}

int mul(int x, int y, int p)
{
    int cnt = 0;
    while (y)
    {
        if (y & 1)
            cnt = (cnt + x) % p;
        x = (x + x) % p;
        y >>= 1;
    }
    return (cnt % p + p) % p;
}

int inv(int a, int b)
{
    int x, y;
    exgcd(a, b, x, y);
    return x;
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
        pi[++cnt] = p, ai[cnt] = mullucas(x, y, p, pi[cnt]);
    return excrt(cnt);
}

signed main()
{
    scanf("%lld%lld%lld", &n, &m, &p);
    printf("%lld\n", (exlucas(n, m, p) % p + p) % p);
    return 0;
}