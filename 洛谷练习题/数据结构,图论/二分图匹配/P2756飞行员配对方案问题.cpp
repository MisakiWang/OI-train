#include <bits/stdc++.h>
using namespace std;

int n, m, cnt, x, y, mat[101];
bool vis[101], mp[101][101];

inline bool find(int x)
{
    for (int i = m + 1; i <= n; i++)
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
    for (int i = 1; i <= m; i++)
    {
        memset(vis, 0, sizeof(vis));
        if (find(i))
            cnt++;
    }
}

int main()
{
    scanf("%d%d", &m, &n);
    while (scanf("%d%d", &x, &y) && x != -1 && y != -1)
        mp[x][y] = 1;
    match();
    printf("%d\n", cnt);
    for (int i = m + 1; i <= n; i++)
        if (mat[i])
            printf("%d %d\n", mat[i], i);
    return 0;
}