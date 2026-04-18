#include <bits/stdc++.h>
using namespace std;

long long f[101][101], n, mp[101][101], m, inf;
double dis[101];

int main()
{
    memset(f, 63, sizeof(f));
    scanf("%d%d", &n, &m);
    for (int i = 1, x, y, w; i <= m; i++)
        scanf("%d%d%d", &x, &y, &w), f[x][y] = f[y][x] = w, mp[x][y] = mp[y][x] = 1;
    inf = f[0][0];
    for (int k = 1; k <= n; k++)
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n; j++)
                if (i != j && j != k && k != i)
                {
                    if (f[i][j] > f[i][k] + f[k][j])
                        f[i][j] = f[i][k] + f[k][j], mp[i][j] = mp[i][k] * mp[k][j];
                    else if (f[i][j] == f[i][k] + f[k][j])
                        mp[i][j] += mp[i][k] * mp[k][j];
                }
    for (int k = 1; k <= n; k++)
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n; j++)
                if (i != j && j != k && k != i)
                    if (f[i][j] == f[i][k] + f[k][j])
                        dis[k] += 1.0 * mp[i][k] * mp[k][j] / mp[i][j];
    for (int i = 1; i <= n; i++)
        printf("%.3lf\n", dis[i]);
    return 0;
}