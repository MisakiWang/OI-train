#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 1001;
int ans, n, m, head[N], cur[N], dep[N], num = 1;
bool vis[N];
struct edge
{
    int nxt, v, w;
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
    for (int i = 0; i <= m; i++)
        cur[i] = head[i], vis[i] = dep[i] = 0;
    queue<int> q;
    q.push(1);
    vis[1] = dep[1] = 1;
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        for (int i = head[u]; i; i = e[i].nxt)
        {
            int v = e[i].v, w = e[i].w;
            if (!dep[v] && w)
            {
                dep[v] = dep[u] + 1;
                if (!vis[v])
                    vis[v] = 1, q.push(v);
            }
        }
    }
    return dep[m];
}

int dfs(int u, int in)
{
    if (u == m || !in)
        return in;
    int res = 0, out = 0;
    for (int i = cur[u]; i; i = e[i].nxt)
    {
        cur[u] = i;
        int v = e[i].v, w = e[i].w;
        if (w && dep[v] == dep[u] + 1)
        {
            res = dfs(v, min(w, in));
            if (!res)
                dep[v] = 0;
            e[i].w -= res, e[i ^ 1].w += res;
            in -= res, out += res;
            if (!in)
                break;
        }
    }
    if (!out)
        dep[u] = 0;
    return out;
}

signed main()
{
    scanf("%lld%lld", &n, &m);
    for (int i = 1, u, v, w; i <= n; i++)
    {
        scanf("%lld%lld%lld", &u, &v, &w);
        add(u, v, w), add(v, u, 0);
    }
    while (bfs())
        ans += dfs(1, 1e9);
    printf("%lld", ans);
    return 0;
}