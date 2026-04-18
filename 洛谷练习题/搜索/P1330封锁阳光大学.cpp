#include <bits/stdc++.h>
using namespace std;

int sum[2], ans, head[10001], num, n, m;
bool col[10001], color, vis[10001];
struct edge
{
    int v, next;
} e[200001];

void add(int u, int v)
{
    e[++num].next = head[u];
    e[num].v = v;
    head[u] = num;
}

bool dfs(int x, bool color)
{
    if (vis[x])
    {
        if (col[x] == color)
            return true;
        return false;
    }
    vis[x] = true;
    col[x] = color;
    sum[col[x]]++;
    bool f = true;
    for (int i = head[x]; i && f; i = e[i].next)
        f = f & dfs(e[i].v, 1 - color);
    return f;
}

int main()
{
    scanf("%d%d", &n, &m);
    for (int i = 1, u, v; i <= m; i++)
    {
        scanf("%d%d", &u, &v);
        add(u, v), add(v, u);
    }
    for (int i = 1; i <= n; i++)
    {
        if (vis[i])
            continue;
        memset(sum, 0, sizeof(sum));
        if (!dfs(i, 0))
        {
            printf("Impossible");
            return 0;
        }
        ans += min(sum[0], sum[1]);
    }
    printf("%d", ans);
    return 0;
}