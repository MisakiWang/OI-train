#include <bits/stdc++.h>
using namespace std;

const int N = 2e5 + 2;
const int M = 1e6 + 6;
int head[N], hd[N], num, n, m, tot, tim, dfn[N], low[N], belong[N], dis[N];
bool vis[N];
stack<int> s;
queue<int> q;
struct edge
{
    int u, v, w, nxt;
} e[M << 1], te[M << 1];

void add1(int u, int v, int w)
{
    e[++num].nxt = head[u];
    e[num].u = u;
    e[num].v = v;
    e[num].w = w;
    head[u] = num;
}

void add2(int u, int v, int w)
{
    te[++num].nxt = hd[u];
    te[num].u = u;
    te[num].v = v;
    te[num].w = w;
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
        ++tot;
        int k;
        do
        {
            k = s.top();
            s.pop();
            vis[k] = 0;
            belong[k] = tot;
        } while (k != x);
    }
}

void spfa(int x)
{
    memset(vis, 0, sizeof(vis));
    memset(dis, 0x3f, sizeof(dis));
    vis[x] = 1;
    dis[x] = 0;
    q.push(x);
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        vis[u] = 0;
        for (int i = hd[u]; i; i = te[i].nxt)
        {
            int v = te[i].v, w = te[i].w;
            if (dis[v] > dis[u] + w)
            {
                dis[v] = dis[u] + w;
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
        scanf("%d%d%d", &u, &v, &w);
        add1(u, v, w);
    }
    for (int i = 1; i <= n; i++)
        if (!dfn[i])
            tarjan(i);
    num = 0;
    for (int i = 1; i <= m; i++)
    {
        int u = e[i].u, v = e[i].v;
        if (belong[u] != belong[v])
            add2(belong[u], belong[v], e[i].w);
    }
    spfa(belong[1]);
    printf("%d", dis[belong[n]]);
    return 0;
}