#include <bits/stdc++.h>
using namespace std;

int n, dep[501], head[501], cur[501], num = 1, ans;
bool vis[501];
struct edge
{
    int nxt, v, w;
} e[1000001];

void add(int u, int v, int w)
{
    e[++num].nxt = head[u];
    e[num].v = v;
    e[num].w = w;
    head[u] = num;
}

bool bfs()
{
    for (int i = 0; i < 501; i++)
        cur[i] = head[i], vis[i] = dep[i] = 0;
    queue<int> q;
    q.push(0);
    vis[0] = 1;
    dep[0] = 1;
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
    return dep['Z' - 'A'];
}

int dfs(int u, int in)
{
    if (u == ('Z' - 'A'))
        return in;
    int res, out = 0;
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
    scanf("%d", &n);
    for (int i = 1; i <= n; i++)
    {
        char u, v;
        int w;
        cin >> u >> v >> w;
        add(u - 'A', v - 'A', w), add(v - 'A', u - 'A', 0);
    }
    while (bfs())
        ans += dfs(0, 1e9);
    printf("%d", ans);
    return 0;
}