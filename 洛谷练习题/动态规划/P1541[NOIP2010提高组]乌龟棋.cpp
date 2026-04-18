#include <bits/stdc++.h>
using namespace std;

int n, m, dis[351], f[51][51][51][51], g[5];

int main()
{
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i++)
        scanf("%d", &dis[i]);
    for (int i = 1, x; i <= m; i++)
        scanf("%d", &x), g[x]++;
    f[0][0][0][0] = dis[1];
    for (int a = 0; a <= g[1]; a++)
        for (int b = 0; b <= g[2]; b++)
            for (int c = 0; c <= g[3]; c++)
                for (int d = 0; d <= g[4]; d++)
                {
                    int in = 1 + a + b * 2 + c * 3 + d * 4;
                    if (a != 0)
                        f[a][b][c][d] = max(f[a][b][c][d], f[a - 1][b][c][d] + dis[in]);
                    if (b != 0)
                        f[a][b][c][d] = max(f[a][b][c][d], f[a][b - 1][c][d] + dis[in]);
                    if (c != 0)
                        f[a][b][c][d] = max(f[a][b][c][d], f[a][b][c - 1][d] + dis[in]);
                    if (d != 0)
                        f[a][b][c][d] = max(f[a][b][c][d], f[a][b][c][d - 1] + dis[in]);
                }
    printf("%d", f[g[1]][g[2]][g[3]][g[4]]);
    return 0;
}