#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 3e5 + 5;
const int p = 998244353;
int a[N], b[N], c[N], n, ans, maxa[N], mina[N], maxb[N], minb[N];

signed main()
{
    scanf("%lld", &n);
    for (int i = 0; i < n; i++)
        scanf("%lld", &a[i]), mina[i] = maxa[i] = a[i];
    for (int i = 0; i < n; i++)
        scanf("%lld", &b[i]), minb[i] = maxb[i] = b[i];
    for (int i = n - 1; i >= 0; i--)
        for (int j = 0; (1 << j) < n; j++)
        {
            int k = i | (1 << j);
            if (k >= n)
                continue;
            mina[i] = min(mina[i], mina[k]);
            maxa[i] = max(maxa[i], maxa[k]);
            minb[i] = min(minb[i], minb[k]);
            maxb[i] = max(maxb[i], maxb[k]);
        }
    c[n] = -0x3f3f3f3f3f3f3f3f;
    for (int i = n - 1; i >= 0; i--)
        c[i] = max(maxa[i] * maxb[i], max(maxa[i] * minb[i], max(mina[i] * maxb[i], max(mina[i] * minb[i], c[i + 1]))));
    for (int i = 0; i < n; i++)
    {
        ans += c[i];
        while (ans < 0)
            ans += p;
        ans %= p;
    }
    return printf("%lld", ans), 0;
}