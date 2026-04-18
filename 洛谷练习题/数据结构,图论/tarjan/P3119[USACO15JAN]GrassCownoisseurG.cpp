#include <bits/stdc++.h>
using namespace std;

const int N = 200001;
int head[N], hd[N], num, n, m, low[N], tim, tot, ans, belong[N], dfn[N], scc[N], dis[N];
bool vis[N];
stack<int> s;
queue<int> q;
struct edge
{
    int v, u, nxt;
} e[N << 1], te[N << 1];

void add(int u, int v)
{
    e[++num].nxt = head[u];
    e[num].u = u;
    e[num].v = v;
    head[u] = num;
}

void add1(int u, int v)
{
    te[++num].nxt = hd[u];
    te[num].u = u;
    te[num].v = v;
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
    if (dfn[x] == low[x])
    {
        tot++;
        int k;
        do
        {
            k = s.top();
            s.pop();
            vis[k] = 0;
            belong[k] = tot;
            scc[tot]++;
        } while (k != x);
    }
}

void spfa(int x)
{
    memset(vis, 0, sizeof(vis));
    vis[x] = 1;
    q.push(x);
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        vis[u] = 0;
        for (int i = hd[u]; i; i = te[i].nxt)
        {
            int v = te[i].v;
            if (dis[v] < dis[u] + scc[v])
            {
                dis[v] = dis[u] + scc[v];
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
        scanf("%d%d", &u, &v), add(u, v);
    for (int i = 1; i <= n; i++)
        if (!dfn[i])
            tarjan(i);
    for (int i = 1; i <= n; i++)
        scc[belong[i] + tot] = scc[belong[i]];
    num = 0;
    for (int i = 1; i <= n; i++)
        for (int j = head[i]; j; j = e[j].nxt)
        {
            int u = i, v = e[j].v;
            if (belong[u] != belong[v])
            {
                add1(belong[u], belong[v]), add1(belong[u] + tot, belong[v] + tot);
                add1(belong[v], belong[u] + tot);
            }
        }
    spfa(belong[1]);
    ans = max(dis[belong[1]], dis[belong[1] + tot]);
    printf("%d", ans);
    return 0;
}