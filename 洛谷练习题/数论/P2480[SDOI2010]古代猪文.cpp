#include <bits/stdc++.h>
#define int long long
using namespace std;

const int mod = 999911659;
int n, g, p, a[5], b[5] = {0, 2, 3, 4679, 35617}, pre[100001];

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

int C(int x, int y, int p)
{
    if (x < y)
        return 0;
    return pre[x] * Pow(pre[y], p - 2, p) % p * Pow(pre[x - y], p - 2, p) % p;
}

int lucas(int x, int y, int p)
{
    if (x < y)
        return 0;
    if (!x)
        return 1;
    return lucas(x / p, y / p, p) * C(x % p, y % p, p) % p;
}

int crt()
{
    int res = 0;
    for (int i = 1; i <= 4; i++)
        res = (res + a[i] * ((mod - 1) / b[i]) % (mod - 1) * Pow((mod - 1) / b[i], b[i] - 2, b[i])) % (mod - 1);
    return res;
}

signed main()
{
    scanf("%lld%lld", &n, &g);
    if (g % mod == 0)
        return printf("0"), 0;
    for (int k = 1; k <= 4; k++)
    {
        pre[0] = 1;
        for (int i = 1; i <= b[k]; i++)
            pre[i] = pre[i - 1] * i % b[k];
        for (int i = 1; i * i <= n; i++)
        {
            if (n % i == 0)
            {
                a[k] = (a[k] + lucas(n, i, b[k])) % b[k];
                if (i * i != n)
                    a[k] = (a[k] + lucas(n, n / i, b[k])) % b[k];
            }
        }
    }
    printf("%lld", Pow(g, crt(), mod));
    return 0;
}