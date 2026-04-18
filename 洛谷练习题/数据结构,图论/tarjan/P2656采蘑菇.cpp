#include <bits/stdc++.h>
using namespace std;

const int N = 80001;
const int M = 200001;
int n, m, head[N], dfn[N], num, low[N], tot, st, tim, belong[N], dis[N], ans[N], head1[N];
bool vis[N];
stack<int> s;

struct edge
{
    int v, nxt, w, u;
    double k;
} e[M << 1], te[M << 1];

void add1(int u, int v, int w, double k)
{
    e[++num].nxt = head[u];
    e[num].u = u;
    e[num].k = k;
    e[num].v = v;
    e[num].w = w;
    head[u] = num;
}

void add2(int u, int v, int w)
{
    te[++num].nxt = head1[u];
    te[num].u = u;
    te[num].v = v;
    te[num].w = w;
    head1[u] = num;
}

void tarjan(int x)
{
    low[x] = dfn[x] = ++tim;
    s.push(x);
    vis[x] = 1;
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
        int k;
        tot++;
        do
        {
            k = s.top();
            s.pop();
            belong[k] = tot;
            vis[k] = 0;
        } while (k != x);
    }
}

void spfa(int x)
{
    memset(ans, -1, sizeof(ans));
    queue<int> q;
    memset(vis, 0, sizeof(vis));
    q.push(belong[x]);
    vis[belong[x]] = 1, ans[belong[x]] = dis[belong[x]];
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        vis[u] = 0;
        for (int i = head1[u]; i; i = te[i].nxt)
        {
            int v = te[i].v, w = te[i].w;
            if (ans[v] < ans[u] + w + dis[v])
            {
                ans[v] = ans[u] + w + dis[v];
                if (!vis[v])
                    q.push(v), vis[v] = 1;
            }
        }
    }
}

int main()
{
    scanf("%d%d", &n, &m);
    for (int i = 1, u, v, w; i <= m; i++)
    {
        double k;
        scanf("%d%d%d%lf", &u, &v, &w, &k);
        add1(u, v, w, k);
    }
    scanf("%d", &st);
    for (int i = 1; i <= n; i++)
        if (!dfn[i])
            tarjan(i);
    num = 0;
    for (int i = 1; i <= m; i++)
    {
        if (belong[e[i].u] == belong[e[i].v])
        {
            int id = belong[e[i].v], w = e[i].w;
            double k = e[i].k;
            while (w)
            {
                dis[id] += w;
                w = (int)w * k;
            }
        }
        else
            add2(belong[e[i].u], belong[e[i].v], e[i].w);
    }
    spfa(st);
    int maxn = 0;
    for (int i = 1; i <= tot; i++)
        maxn = max(maxn, ans[i]);
    printf("%d", maxn);
    return 0;
}