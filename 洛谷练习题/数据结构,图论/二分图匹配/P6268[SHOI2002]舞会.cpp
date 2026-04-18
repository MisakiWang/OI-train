#include <bits/stdc++.h>
using namespace std;

const int N = 1001;
int n, m, cnt, col[N], mat[N];
bool mp[N][N], vis[N];

void cor(int u, int pre, int c)
{
    col[u] = c;
    for (int i = 1; i <= n; i++)
        if (mp[u][i] && !col[i])
            cor(i, u, 3 - c);
}

bool find(int x)
{
    for (int i = 1; i <= n; i++)
        if (mp[x][i] && !vis[i])
        {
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
        if (col[i] != 1)
            continue;
        memset(vis, 0, sizeof(vis));
        if (find(i))
            cnt++;
    }
}

int main()
{
    scanf("%d%d", &n, &m);
    for (int i = 1, u, v; i <= m; i++)
    {
        scanf("%d%d", &u, &v);
        u++, v++;
        mp[u][v] = mp[v][u] = 1;
    }
    for (int i = 1; i <= n; i++)
        if (!col[i])
            cor(i, 0, 1);
    match();
    printf("%d", n - cnt);
    return 0;
}