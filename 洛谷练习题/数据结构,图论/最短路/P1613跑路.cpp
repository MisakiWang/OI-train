#include <bits/stdc++.h>
using namespace std;

const int N = 100;
int dp[N][N][N], mp[N][N], n, m;

int main()
{
    memset(mp, 0x3f, sizeof(mp));
    scanf("%d%d", &n, &m);
    for (int i = 1, u, v; i <= m; i++)
        scanf("%d%d", &u, &v), dp[u][v][0] = mp[u][v] = 1;
    for (int i = 1; i <= 63; i++)
        for (int k = 1; k <= n; k++)
            for (int j = 1; j <= n; j++)
                for (int l = 1; l <= n; l++)
                    if (dp[k][j][i - 1] && dp[j][l][i - 1])
                        dp[k][l][i] = 1, mp[k][l] = 1;
    for (int k = 1; k <= n; k++)
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n; j++)
                if (i != j && j != k && k != i)
                    mp[i][j] = min(mp[i][j], mp[i][k] + mp[k][j]);
    printf("%d", mp[1][n]);
    return 0;
}
