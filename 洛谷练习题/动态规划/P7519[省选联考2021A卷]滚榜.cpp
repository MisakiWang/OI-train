#include <bits/stdc++.h>
using namespace std;

const int maxn = 13;
int n, m, all, a[20], no[1 << maxn | 1];
long long f[1 << maxn | 1][20][501], ans;

int lowbit(int x) { return x & (-x); }

signed main()
{
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i++)
    {
        scanf("%d", &a[i]);
        if (a[i] > a[a[0]])
            a[0] = i;
        no[1 << (i - 1)] = i;
    }
    all = (1 << n) - 1;
    for (int i = 1; i <= n; i++)
    {
        int t = n * (a[a[0]] - a[i] + (i > a[0]));
        if (t <= m)
            f[1 << (i - 1)][i][t] = 1;
    }
    for (int i = 1; i < all; i++)
    {
        int t = 0;
        for (int j = 1; j <= maxn; j++)
            if (i & (1 << (j - 1)))
                t++;
        for (int j = i; j; j -= lowbit(j))
            for (int sum = 0; sum <= m; sum++)
            {
                int p = no[lowbit(j)];
                for (int k = 1; k <= n; k++)
                    if (!(i & (1 << (k - 1))))
                    {
                        int tar = sum + (n - t) * max(0, (p < k) + a[p] - a[k]);
                        if (tar <= m)
                            f[i | (1 << (k - 1))][k][tar] += f[i][p][sum];
                    }
            }
    }
    for (int i = 0; i <= m; i++)
        for (int j = 1; j <= n; j++)
            ans += f[all][j][i];
    printf("%lld", ans);
    return 0;
}