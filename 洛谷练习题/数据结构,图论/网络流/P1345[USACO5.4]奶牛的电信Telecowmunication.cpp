#include <bits/stdc++.h>
using namespace std;

const int N = 10001;
const int inf = 1e9;
int n, m, s, t, dep[N], head[N], num = 1, ans, cur[N];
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
    for (int i = 0; i <= n * 2; i++)
        cur[i] = head[i], dep[i] = vis[i] = 0;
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
                    q.push(v), vis[v] = 1;
            }
        }
    }
    return dep[t];
}

int dfs(int in, int x)
{
    if (x == t)
        return in;
    int res, out = 0;
    for (int i = cur[x]; i && in; i = e[i].nxt)
    {
        cur[x] = i;
        int v = e[i].v, w = e[i].w;
        if (w && dep[v] == dep[x] + 1)
        {
            res = dfs(min(in, w), v);
            e[i].w -= res, e[i ^ 1].w += res;
            in -= res, out += res;
        }
    }
    if (!out)
        dep[x] = 0;
    return out;
}

int main()
{
    scanf("%d%d%d%d", &n, &m, &s, &t);
    for (int i = 1; i <= n; i++)
        add(i, i + n, 1), add(i + n, i, 0);
    for (int i = 1, u, v; i <= m; i++)
    {
        scanf("%d%d", &u, &v);
        add(u + n, v, inf), add(v, u + n, 0);
        add(v + n, u, inf), add(u, v + n, 0);
    }
    s += n;
    while (bfs())
        ans += dfs(1e9, s);
    return printf("%d", ans), 0;
}