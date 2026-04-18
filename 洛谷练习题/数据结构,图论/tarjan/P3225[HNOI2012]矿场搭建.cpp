#include <bits/stdc++.h>
using namespace std;

const int N = 5e6 + 5;
int head[N], m, tim, low[N], dfn[N], C, tot, vis[N];
long long ans, sum, num, cnt;
bool cut[N];

struct edge
{
    int v, nxt;
} e[N];

void add(int u, int v)
{
    e[++num].nxt = head[u];
    e[num].v = v;
    head[u] = num;
}

void tarjan(int u, int fa)
{
    dfn[u] = low[u] = ++tim;
    int c = 0;
    for (int i = head[u]; i; i = e[i].nxt)
    {
        int v = e[i].v;
        if (!dfn[v])
        {
            tarjan(v, fa);
            low[u] = min(low[u], low[v]);
            if (low[v] >= dfn[u] && u != fa)
                cut[u] = 1;
            if (u == fa)
                c++;
        }
        low[u] = min(low[u], dfn[v]);
    }
    if (c >= 2 && u == fa)
        cut[u] = 1;
}

void dfs(int x)
{
    num++;
    vis[x] = tot;
    for (int i = head[x]; i; i = e[i].nxt)
    {
        int v = e[i].v;
        if (cut[v] && vis[v] != tot)
            cnt++, vis[v] = tot;
        if (!vis[v])
            dfs(v);
    }
    return;
}

int main()
{
    while (scanf("%d", &m) && m)
    {
        C++;
        int n = 0;
        sum = num = tot = tim = 0, ans = 1;
        memset(head, 0, sizeof(head));
        memset(e, 0, sizeof(0));
        memset(dfn, 0, sizeof(dfn));
        memset(low, 0, sizeof(low));
        memset(cut, 0, sizeof(cut));
        memset(vis, 0, sizeof(vis));
        for (int i = 1, u, v; i <= m; i++)
        {
            scanf("%d%d", &u, &v);
            add(u, v), add(v, u);
            n = max(n, max(u, v));
        }
        for (int i = 1; i <= n; i++)
            if (!dfn[i])
                tarjan(i, i);
        for (int i = 1; i <= n; i++)
        {
            if (!vis[i] && !cut[i])
            {
                cnt = num = 0;
                tot++;
                dfs(i);
                if (cnt == 0)
                {
                    sum += 2;
                    ans *= (num - 1) * num / 2;
                }
                if (cnt == 1)
                {
                    sum += 1;
                    ans *= num;
                }
            }
        }
        printf("Case %d: %lld %lld\n", C, sum, ans);
    }
    return 0;
}