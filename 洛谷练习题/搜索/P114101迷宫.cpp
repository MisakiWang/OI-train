#include <bits/stdc++.h>
using namespace std;

int dx[5] = {0, -1, 1, 0, 0};
int dy[5] = {0, 0, 0, -1, 1};
int n, m, ans[100001], x, y, vis[1001][1001];
char s[1001][1001];

void dfs(int x, int y, int z, int col)
{
    if (x < 0 || y >= n || x < 0 || y >= n || vis[x][y] || s[x][y] - '0' != z)
        return;
    vis[x][y] = col;
    ans[col]++;
    for (int i = 1; i <= 4; i++)
        dfs(x + dx[i], y + dy[i], !z, col);
}
int main()
{
    scanf("%d%d", &n, &m);
    for (int i = 0; i < n; i++)
        scanf("%s", s[i]);
    for (int i = 1; i <= m; i++)
    {
        scanf("%d%d", &x, &y);
        x--, y--;
        if (!vis[x][y])
            dfs(x, y, s[x][y] - '0', i);
        else
            ans[i] = ans[vis[x][y]];
    }
    for (int i = 1; i <= m; i++)
        printf("%d\n", ans[i]);
    return 0;
}
