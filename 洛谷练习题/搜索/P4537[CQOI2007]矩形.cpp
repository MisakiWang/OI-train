#include <bits/stdc++.h>
using namespace std;

int n, m, ans;
int dx[] = {0, 1, -1, 0, 0}, dy[] = {0, 0, 0, 1, -1};
bool vis[15][15];

void dfs(int x, int y)
{
    if (x < 1 || x >= n || y < 1 || y >= m)
        ans++;
    else
    {
        vis[x][y] = 1;
        for (int i = 1; i <= 4; i++)
        {
            int xx = x + dx[i], yy = y + dy[i];
            if (!vis[xx][yy])
                dfs(xx, yy);
        }
        vis[x][y] = 0;
    }
}

int main()
{
    scanf("%d%d", &n, &m);
    for (int i = 1; i < n; i++)
    {
        memset(vis, 0, sizeof(vis));
        vis[i][0] = 1;
        dfs(i, 1);
    }
    for (int i = 1; i < m; i++)
    {
        memset(vis, 0, sizeof(vis));
        vis[0][i] = 1;
        dfs(1, i);
    }
    printf("%d", ans);
    return 0;
}