#include <bits/stdc++.h>
using namespace std;

const int N = 5e5 + 5;
int low[N], dfn[N], belong[N], scc[N], tot, num, tim, st, p, loc, n, ans, m, head[N], hd[N], dis[N], f[N];
bool vis[N];
stack<int> s;
struct edge
{
    int u, v, nxt;
} e[N], te[N];

void add1(int u, int v)
{
    e[++num].nxt = head[u];
    e[num].v = v;
    e[num].u = u;
    head[u] = num;
}

void add2(int u, int v)
{
    te[++num].nxt = hd[u];
    te[num].v = v;
    te[num].u = u;
    hd[u] = num;
}

void tarjan(int x)
{
    low[x] = dfn[x] = ++tim;
    vis[x] = 1;
    s.push(x);
    for (int i = head[x]; i; i = e[i].nxt)
    {
        int v = e[i].v;
        if (!dfn[v])
        {
            tarjan(v);
            low[x] = min(low[x], low[v]);
        }
        else if (vis[v])
            low[x] = min(low[x], dfn[v]);
    }
    if (low[x] == dfn[x])
    {
        int k;
        tot++;
        do
        {
            k = s.top();
            s.pop();
            vis[k] = 0;
            belong[k] = tot;
            scc[tot] += dis[k];
        } while (k != x);
    }
}

void spfa(int x)
{
    memset(vis, 0, sizeof(vis));
    queue<int> q;
    q.push(x);
    vis[x] = 1;
    f[x] = scc[x];
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        vis[u] = 0;
        for (int i = hd[u]; i; i = te[i].nxt)
        {
            int v = te[i].v;
            if (f[v] < f[u] + scc[v])
            {
                f[v] = f[u] + scc[v];
                if (!vis[v])
                    q.push(v), vis[v] = 1;
            }
        }
    }
}

int main()
{
    scanf("%d%d", &n, &m);
    for (int i = 1, u, v; i <= m; i++)
    {
        scanf("%d%d", &u, &v);
        add1(u, v);
    }
    for (int i = 1; i <= n; i++)
        scanf("%d", &dis[i]);
    scanf("%d%d", &st, &p);
    for (int i = 1; i <= n; i++)
        if (!dfn[i])
            tarjan(i);
    num = 0;
    for (int i = 1; i <= m; i++)
    {
        int u = e[i].u, v = e[i].v;
        if (belong[u] != belong[v])
            add2(belong[u], belong[v]);
    }
    spfa(belong[st]);
    for (int i = 1; i <= p; i++)
    {
        scanf("%d", &loc);
        ans = max(ans, f[belong[loc]]);
    }
    printf("%d", ans);
    return 0;
}