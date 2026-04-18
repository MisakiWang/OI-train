#include <bits/stdc++.h>
using namespace std;

int l[1001][1001], r[1001][1001], up[1001][1001], ans = 1, n, t, mp[1001][1001];

int main()
{
    scanf("%d%d", &n, &t);
    for (int i = 1, x, y; i <= t; i++)
        scanf("%d%d", &x, &y), mp[x][y] = 1;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            if (!mp[i][j])
                l[i][j] = r[i][j] = j, up[i][j] = 1;
    for (int i = 1; i <= n; i++)
    {
        for (int j = 2; j <= n; j++)
            if (!mp[i][j] && !mp[i][j - 1])
                l[i][j] = l[i][j - 1];
        for (int j = n - 1; j; j--)
            if (!mp[i][j] && !mp[i][j + 1])
                r[i][j] = r[i][j + 1];
    }
    for (int i = 2; i <= n; i++)
        for (int j = 1; j <= n; j++)
        {
            if (!mp[i][j] & !mp[i - 1][j])
            {
                up[i][j] = up[i - 1][j] + 1;
                l[i][j] = max(l[i][j], l[i - 1][j]);
                r[i][j] = min(r[i][j], r[i - 1][j]);
            }
            ans = max(ans, min(up[i][j], r[i][j] - l[i][j] + 1));
        }
    printf("%d", ans);
    return 0;
}