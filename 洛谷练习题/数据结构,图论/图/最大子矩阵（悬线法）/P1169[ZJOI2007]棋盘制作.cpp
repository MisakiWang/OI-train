#include <bits/stdc++.h>
using namespace std;

int l[2001][2001], r[2001][2001], up[2001][2001], mp[2001][2001], n, m, ans1, ans2;

int main()
{
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
        {
            scanf("%d", &mp[i][j]);
            l[i][j] = r[i][j] = j;
            up[i][j] = 1;
        }
    for (int i = 1; i <= n; i++)
    {
        for (int j = 2; j <= m; j++)
            if (mp[i][j] ^ mp[i][j - 1])
                l[i][j] = l[i][j - 1];
        for (int j = m - 1; j; j--)
            if (mp[i][j] ^ mp[i][j + 1])
                r[i][j] = r[i][j + 1];
    }
    for (int i = 2; i <= n; i++)
        for (int j = 1; j <= m; j++)
        {
            if (mp[i][j] ^ mp[i - 1][j])
            {
                up[i][j] = up[i - 1][j] + 1;
                l[i][j] = max(l[i][j], l[i - 1][j]);
                r[i][j] = min(r[i][j], r[i - 1][j]);
            }
            ans1 = max(ans1, (r[i][j] - l[i][j] + 1) * up[i][j]);
            ans2 = max(ans2, min(r[i][j] - l[i][j] + 1, up[i][j]) * min(r[i][j] - l[i][j] + 1, up[i][j]));
        }
    printf("%d\n%d", ans2, ans1);
    return 0;
}