#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 101;
int n, m[N], mul = 1, M[N], a[N], ans;

void exgcd(int a, int b, int &x, int &y)
{
    if (!b)
    {
        x = 1, y = 0;
        return;
    }
    exgcd(b, a % b, y, x);
    y -= a / b * x;
}

signed main()
{
    scanf("%lld", &n);
    for (int i = 1; i <= n; i++)
    {
        scanf("%lld%lld", &m[i], &a[i]);
        mul *= m[i];
    }
    for (int i = 1; i <= n; i++)
    {
        M[i] = mul / m[i];
        int x = 0, y = 0;
        exgcd(M[i], m[i], x, y);
        ans += a[i] * M[i] * (x < 0 ? x + m[i] : x);
    }
    printf("%lld", ans % mul);
    return 0;
}