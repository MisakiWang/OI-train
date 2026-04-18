#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 5e6 + 6;
int n, p, k, lst, sum, x, y, a[N], aft[N], mul, cnt;

inline void exgcd(int a, int b, int &x, int &y)
{
    if (!b)
    {
        x = 1, y = 0;
        return;
    }
    exgcd(b, a % b, y, x);
    y -= a / b * x;
}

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

signed main()
{
    n = read(), p = read(), k = read();
    aft[n + 1] = 1;
    for (int i = 1; i <= n; i++)
        a[i] = read();
    for (int i = n; i >= 1; i--)
        aft[i] = aft[i + 1] * a[i] % p;
    exgcd(aft[1], p, x, y);
    lst = (x % p + p) % p;
    mul = k;
    for (int i = 1; i <= n; i++)
    {
        cnt = lst * a[i] % p;
        sum = (sum + (mul * lst % p) * aft[i + 1] % p) % p;
        lst = cnt;
        mul = mul * k % p;
    }
    return printf("%lld", sum % p), 0;
}