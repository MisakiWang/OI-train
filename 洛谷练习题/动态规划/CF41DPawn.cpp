#include <bits/stdc++.h>
#define int long long
using namespace std;

int n, m, K, mp[101][101], ans = -1, fg, pre[101][101][901];
char a;
bool f[101][101][910];

void dfs(int x, int y, int sum)
{
    if (x == n)
    {
        printf("%lld\n", y);
        return;
    }
    if (pre[x][y][sum] == 1)
        dfs(x + 1, y - 1, sum - mp[x][y]);
    else if (pre[x][y][sum] == 2)
        dfs(x + 1, y + 1, sum - mp[x][y]);
    if (pre[x][y][sum] == 1)
        printf("R");
    else if (pre[x][y][sum] == 2)
        printf("L");
    return;
}

signed main()
{
    scanf("%lld%lld%lld", &n, &m, &K);
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            cin >> a, mp[i][j] = a - '0';
    for (int i = 1; i <= m; i++)
        f[n][i][mp[n][i]] = 1;
    for (int i = n - 1; i >= 1; i--)
    {
        for (int j = 1; j <= m; j++)
        {
            for (int k = mp[i][j]; k <= 900; k++)
            {
                if (j - 1 >= 1 && f[i + 1][j - 1][k - mp[i][j]])
                    f[i][j][k] = 1, pre[i][j][k] = 1;
                if (j + 1 <= m && f[i + 1][j + 1][k - mp[i][j]])
                    f[i][j][k] = 1, pre[i][j][k] = 2;
            }
        }
    }
    for (int i = 1; i <= m; i++)
        for (int j = 0; j <= 900; j++)
            if (f[1][i][j] && j % (K + 1) == 0)
                if (j > ans)
                    ans = max(ans, j), fg = i;
    if (ans == -1)
        puts("-1");
    else
    {
        printf("%lld\n", ans);
        dfs(1, fg, ans);
    }
    return 0;
}