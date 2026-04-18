#include <bits/stdc++.h>
using namespace std;

int n, m, e, cnt, mat[501], k;
bool mp[501][501], vis[501];

bool find(int x)
{
    for (int i = 1; i <= m; i++)
        if (mp[x][i])
        {
            if (vis[i])
                continue;
            vis[i] = 1;
            if (!mat[i] || find(mat[i]))
            {
                mat[i] = x;
                return true;
            }
        }
    return false;
}

void match()
{
    for (int i = 1; i <= n; i++)
    {
        memset(vis, 0, sizeof(vis));
        if (find(i))
            cnt++;
    }
}

int main()
{
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i++)
    {
        scanf("%d", &k);
        for (int j = 1; j <= k; j++)
            scanf("%d", &e), mp[i][e] = 1;
    }
    match();
    printf("%d", cnt);
    return 0;
}