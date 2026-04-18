#include <bits/stdc++.h>
using namespace std;

int l[1001][1001], r[1001][1001], up[1001][1001], mp[1001][1001], n, m, ans;
char a;

int main()
{
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
        {
            cin >> a;
            if (a == 'F')
            {
                mp[i][j] = 1;
                l[i][j] = r[i][j] = j;
                up[i][j] = 1;
            }
        }
    for (int i = 1; i <= n; i++)
    {
        for (int j = 2; j <= m; j++)
            if (mp[i][j] && mp[i][j - 1])
                l[i][j] = l[i][j - 1];
        for (int j = m - 1; j >= 1; j--)
            if (mp[i][j] && mp[i][j + 1])
                r[i][j] = r[i][j + 1];
    }
    for (int i = 2; i <= n; i++)
        for (int j = 1; j <= m; j++)
        {
            if (mp[i][j] && mp[i - 1][j])
            {
                up[i][j] = up[i - 1][j] + 1;
                l[i][j] = max(l[i][j], l[i - 1][j]);
                r[i][j] = min(r[i][j], r[i - 1][j]);
            }
            ans = max(ans, up[i][j] * (r[i][j] - l[i][j] + 1));
        }
    printf("%d", ans * 3);
    return 0;
}