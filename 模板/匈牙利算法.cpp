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
} //不能写成mp[u][v] = mp[v][u] = 1;