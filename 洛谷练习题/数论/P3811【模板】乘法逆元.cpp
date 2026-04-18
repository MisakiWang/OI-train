#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 3e6 + 6;
int n, p, x, y, pre[N], k, aft, ans[N];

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

signed main()
{
    scanf("%lld%lld", &n, &p);
    pre[0] = 1;
    for (int i = 1; i <= n; i++)
        pre[i] = pre[i - 1] * i % p;
    exgcd(pre[n], p, x, y);
    aft = x;
    for (int i = n; i >= 1; i--)
    {
        k = aft * i % p;
        ans[i] = aft * pre[i - 1] % p;
        aft = k;
    }
    for (int i = 1; i <= n; i++)
        printf("%lld\n", (ans[i] + p) % p);
    return 0;
}