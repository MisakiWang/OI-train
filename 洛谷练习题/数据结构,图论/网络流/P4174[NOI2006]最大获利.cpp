#include <bits/stdc++.h>
using namespace std;

const int N = 5e5 + 5;
const int inf = 1e9;
int n, m, p[N], ans, head[N], cur[N], dep[N], s, t, maxn, num = 1;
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
    for (int i = 0; i <= n + m + 1; i++)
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
            int v = e[i].v;
            if (e[i].w && !dep[v])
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
            res = dfs(v, min(w, in));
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
    s = 0, t = n + m + 1;
    for (int i = 1, w; i <= n; i++)
    {
        scanf("%d", &w);
        add(i, t, w), add(t, i, 0);
    }
    for (int i = 1, w, a, b; i <= m; i++)
    {
        scanf("%d%d%d", &a, &b, &w);
        ans += w;
        add(s, i + n, w), add(i + n, s, 0);
        add(i + n, a, inf), add(a, i + n, 0);
        add(i + n, b, inf), add(b, i + n, 0);
    }
    while (bfs())
        maxn += dfs(s, 1e9);
    printf("%d", ans - maxn);
    return 0;
}