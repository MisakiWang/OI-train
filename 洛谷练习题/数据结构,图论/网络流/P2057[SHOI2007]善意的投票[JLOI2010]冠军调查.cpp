#include <bits/stdc++.h>
using namespace std;

const int N = 10001;
int n, s, t, head[N], cur[N], dep[N], num = 1, m, ans, d[N], a, b;
bool vis[N];
struct edge
{
    int v, nxt, w;
} e[N << 1];

void add(int u, int v, int w)
{
    e[++num].nxt = head[u];
    e[num].v = v;
    e[num].w = w;
    head[u] = num;
}

bool bfs()
{
    for (int i = 0; i <= t; i++)
        cur[i] = head[i], vis[i] = dep[i] = 0;
    queue<int> q;
    q.push(s);
    vis[s] = dep[s] = 1;
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        for (int i = head[u]; i; i = e[i].nxt)
        {
            int v = e[i].v, w = e[i].w;
            if (w && !dep[v])
            {
                dep[v] = dep[u] + 1;
                if (!vis[v])
                    vis[v] = 1, q.push(v);
            }
        }
    }
    return dep[t];
}

int dfs(int u, int in)
{
    if (u == t)
        return in;
    int out = 0, res;
    for (int i = cur[u]; i && in; i = e[i].nxt)
    {
        cur[u] = i;
        int v = e[i].v, w = e[i].w;
        if (w && dep[v] == dep[u] + 1)
        {
            res = dfs(v, min(in, w));
            e[i].w -= res, e[i ^ 1].w += res;
            in -= res, out += res;
        }
    }
    if (!out)
        dep[u] = 0;
    return out;
}

int main()
{
    scanf("%d%d", &n, &m);
    s = 0, t = n + 1;
    for (int i = 1; i <= n; i++)
    {
        scanf("%d", &d[i]);
        if (d[i])
            add(s, i, 1), add(i, s, 0);
        else
            add(i, t, 1), add(t, i, 0);
    }
    for (int i = 1, u, v; i <= m; i++)
    {
        scanf("%d%d", &u, &v);
        if (d[u])
            add(u, v, 1), add(v, u, 0);
        else if (d[v])
            add(v, u, 1), add(u, v, 0);
    }
    while (bfs())
        ans += dfs(s, 1e9);
    return printf("%d", ans), 0;
}