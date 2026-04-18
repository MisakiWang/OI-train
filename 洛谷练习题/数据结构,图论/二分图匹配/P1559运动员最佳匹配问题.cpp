#include <bits/stdc++.h>
using namespace std;

const int N = 21;
const int INF = 0x3f3f3f3f;
int n, mp[N][N], visx[N], visy[N], cx[N], cy[N], wx[N], wy[N], cntx, cnty, slack[N];

bool dfs(int u)
{
    visx[u] = 1;
    for (int v = 1; v <= cnty; v++)
        if (!visy[v] && mp[u][v])
        {
            int t = wx[u] + wy[v] - mp[u][v];
            if (t == 0)
            {
                visy[v] = 1;
                if (!cy[v] || dfs(cy[v]))
                {
                    cx[u] = v;
                    cy[v] = u;
                    return true;
                }
            }
            else if (t > 0)
                slack[v] = min(slack[v], t);
        }
    return false;
}

int km()
{
    for (int i = 1; i <= cntx; i++)
        for (int j = 1; j <= cnty; j++)
            if (mp[i][j])
                wx[i] = max(wx[i], mp[i][j]);
    for (int i = 1; i <= cntx; i++)
    {
        memset(slack, INF, sizeof(slack));
        while (1)
        {
            memset(visx, 0, sizeof(visx));
            memset(visy, 0, sizeof(visy));
            if (dfs(i))
                break;
            int minz = INF;
            for (int j = 1; j <= cnty; j++)
                if (!visy[j] && minz > slack[j])
                    minz = slack[j];
            for (int j = 1; j <= cntx; j++)
                if (visx[j])
                    wx[j] -= minz;
            for (int j = 1; j <= cnty; j++)
                if (visy[j])
                    wy[j] += minz;
                else
                    slack[j] -= minz;
        }
    }
    int ans = 0;
    for (int i = 1; i <= cntx; i++)
        if (cx[i])
            ans += mp[i][cx[i]];
    return ans;
}

int main()
{
    scanf("%d", &n);
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            scanf("%d", &mp[i][j]);
    for (int i = 1; i <= n; i++)
        for (int j = 1, k; j <= n; j++)
            scanf("%d", &k), mp[j][i] *= k;
    cntx = cnty = n;
    printf("%d", km());
    return 0;
}