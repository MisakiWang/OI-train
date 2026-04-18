#include <bits/stdc++.h>
using namespace std;

int n, m, mp[21][21], f[1 << 21];

int main()
{
    // freopen("kronican.in", "r", stdin);
    // freopen("kronican.out", "w", stdout);
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            scanf("%d", &mp[i][j]);
    memset(f, 63, sizeof(f));
    f[(1 << n) - 1] = 0;
    for (int i = (1 << n) - 1; i >= 1; i--)
        for (int j = 0; j < n; j++)
        {
            if (!(i & (1 << j)))
                for (int k = 0; k < n; k++)
                    if (i & (1 << k))
                        f[i] = min(f[i], f[i ^ (1 << j)] + mp[j + 1][k + 1]);
        }
    int ans = 1e9;
    for (int i = 0; i < (1 << n); i++)
    {
        int cnt = 0;
        for (int j = 0; j < n; j++)
            if (i & (1 << j))
                cnt++;
        if (cnt <= m)
            ans = min(ans, f[i]);
    }
    printf("%d", ans);
    return 0;
}