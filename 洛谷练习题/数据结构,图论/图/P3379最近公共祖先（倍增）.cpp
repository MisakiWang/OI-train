#include <bits/stdc++.h>
using namespace std;
const int maxn = 500002;
int f[maxn][25], deep[maxn], head[maxn << 1];
int n, m, s, tot;
struct bian
{
    int next, v;
} b[maxn << 1];
void add(int u, int v)
{
    b[++tot].next = head[u];
    b[tot].v = v;
    head[u] = tot;
}
void dfs(int x, int fa)
{
    deep[x] = deep[fa] + 1;
    f[x][0] = fa;
    for (int i = 1; (1 << i) <= deep[x]; i++)
        f[x][i] = f[f[x][i - 1]][i - 1];
    for (int i = head[x]; i != -1; i = b[i].next)
        if (b[i].v != fa)
            dfs(b[i].v, x);
}
int lca(int x, int y)
{
    if (deep[x] > deep[y])
        swap(x, y);
    for (int i = 20; i >= 0; i--)
        if (deep[x] <= deep[y] - (1 << i))
            y = f[y][i];
    if (x == y)
        return x;
    for (int i = 20; i >= 0; i--)
        if (f[x][i] != f[y][i])
        {
            if (f[x][i] == f[y][i])
                continue;
            x = f[x][i];
            y = f[y][i];
        }
    return f[x][0];
}
int main()
{
    memset(head, -1, sizeof(head));
    int x, y;
    scanf("%d%d%d", &n, &m, &s);
    for (int i = 1; i <= n - 1; i++)
    {
        scanf("%d%d", &x, &y);
        add(x, y), add(y, x);
    }
    dfs(s, 0);
    for (int i = 1; i <= m; i++)
    {
        scanf("%d%d", &x, &y);
        printf("%d\n", lca(x, y));
    }
    return 0;
}