#include <bits/stdc++.h>
using namespace std;
int f[50001], n, m, e, ans, mat[501];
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
    int cnt = 0;
    for (int i = 1; i <= n; i++)
    {
        memset(vis, 0, sizeof(vis));
        if (find(i))
            cnt++;
    }
    ans = cnt;
}
int main()
{
    scanf("%d%d%d", &n, &m, &e);
    for (int i = 1; i <= e; i++)
    {
        int u, v;
        scanf("%d%d", &u, &v);
        mp[u][v] = 1;
    }
    match();
    printf("%d \n", ans);
    return 0;
}