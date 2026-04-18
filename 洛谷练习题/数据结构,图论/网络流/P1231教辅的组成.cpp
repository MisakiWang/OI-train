#include <bits/stdc++.h>
using namespace std;

const int N = 500001;
int n1, n2, n3, m1, m2, dep[N], cur[N], head[N], num = 1, s, t, ans;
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
    dep[s] = vis[s] = 1;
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
    scanf("%d%d%d%d", &n1, &n2, &n3, &m1);
    s = 0, t = 1 + n1 * 2 + n2 + n3;
    for (int i = 1, u, v; i <= m1; i++)
    {
        scanf("%d%d", &u, &v);
        add(v, u + n2, 1), add(u + n2, v, 0);
    }
    scanf("%d", &m2);
    for (int i = 1, u, v; i <= m2; i++)
    {
        scanf("%d%d", &u, &v);
        add(u + n2 + n1, v + n2 + n1 * 2, 1), add(v + n2 + n1 * 2, u + n2 + n1, 0);
    }
    for (int i = 1; i <= n1; i++)
        add(i + n2, i + n2 + n1, 1), add(i + n2 + n1, i + n2, 0);
    for (int i = 1; i <= n2; i++)
        add(0, i, 1), add(i, 0, 0);
    for (int i = 1; i <= n3; i++)
        add(i + n2 + n1 * 2, t, 1), add(t, i + n2 + n1 * 2, 0);
    while (bfs())
        ans += dfs(s, 1e9);
    printf("%d", ans);
    return 0;
}