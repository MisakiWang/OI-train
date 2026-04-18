#include <bits/stdc++.h>
using namespace std;

int n, m, ans, dx[4] = {1, 0, -1, 0}, dy[4] = {0, 1, 0, -1}, vis[10][10];

void dfs(int x, int y)
{
    vis[x][y] = 1;
    if (x == 1 || y == m || x == n || y == 1)
    {
        ans++;
        vis[x][y] = 0;
        return;
    }
    for (int i = 0; i < 4; i++)
    {
        int xx = x + dx[i], yy = y + dy[i];
        if (xx < 1 || yy < 1 || xx > n || yy > m || vis[xx][yy])
            continue;
        dfs(xx, yy);
    }
    vis[x][y] = 0;
}

int main()
{
    scanf("%d%d", &n, &m);
    n++, m++;
    memset(vis, 0, sizeof(vis));
    for (int i = 2; i < n; i++)
    {
        vis[i][1] = 1;
        dfs(i, 2);
        vis[i][1] = 0;
    }
    for (int i = 2; i < m; i++)
    {
        vis[1][i] = 1;
        dfs(2, i);
        vis[1][i] = 0;
    }
    printf("%d", ans);
    return 0;
}