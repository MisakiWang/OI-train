#include <bits/stdc++.h>
using namespace std;

int n, m, e, cnt, mat[501];
bool mp[501][501], vis[501];

inline bool find(int x)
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

inline void match()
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
    scanf("%d%d%d", &n, &m, &e);
    for (int i = 1; i <= e; i++)
    {
        int u, v;
        scanf("%d%d", &u, &v);
        mp[u][v] = 1; //不能写成mp[u][v] = mp[v][u] = 1;
    }
    match();
    printf("%d \n", cnt);
    return 0;
}