#include <bits/stdc++.h>
using namespace std;

const int N = 201;
int n, m, f[N][N], vis[N][N];
bool fg, ans[N];

int main()
{
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            if (i != j)
                f[i][j] = 1e9;
    for (int i = 1, u, v, w; i <= m; i++)
        scanf("%d%d%d", &u, &v, &w), f[u][v] = f[v][u] = w;
    for (int k = 1; k <= n; k++)
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n; j++)
                if (i != j && j != k && k != i)
                {
                    if (f[i][j] == f[i][k] + f[k][j])
                        vis[i][j] = 0;
                    if (f[i][j] > f[i][k] + f[k][j])
                        f[i][j] = f[i][k] + f[k][j], vis[i][j] = k;
                }
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            if (vis[i][j])
                ans[vis[i][j]] = 1;
    for (int i = 1; i <= n; i++)
        if (ans[i])
            printf("%d ", i), fg = 1;
    if (!fg)
        printf("No important cities.");
    return 0;
}