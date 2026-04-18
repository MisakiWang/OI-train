#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 11;
int m[N], M[N], a[N], k, mul = 1, ans;

int qmul(int a, int b, int mod)
{
    int ans = 0;
    while (b > 0)
    {
        if (b & 1)
            ans = (ans + a) % mod;
        a = (a + a) % mod;
        b >>= 1;
    }
    return ans;
}

void exgcd(int a, int b, int &x, int &y)
{
    if (!b)
    {
        x = 1, y = 0;
        return;
    }
    exgcd(b, a % b, x, y);
    int z = x;
    x = y, y = z - a / b * y;
}

signed main()
{
    scanf("%lld", &k);
    for (int i = 1; i <= k; i++)
        scanf("%lld", &a[i]);
    for (int i = 1; i <= k; i++)
    {
        scanf("%lld", &m[i]);
        mul *= m[i];
    }
    for (int i = 1; i <= k; i++)
    {
        M[i] = mul / m[i];
        int x = 0, y = 0;
        exgcd(M[i], m[i], x, y);
        ans = (ans + qmul(qmul(a[i], M[i], mul), (x < 0 ? x + m[i] : x), mul)) % mul;
    }
    return printf("%lld", ans), 0;
}