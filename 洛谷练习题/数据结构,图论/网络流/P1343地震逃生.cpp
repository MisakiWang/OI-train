#include <bits/stdc++.h>
using namespace std;

const int N = 2001;
const int M = 20001;
int n, m, num = 1, head[N], dep[N], vis[N], cur[N], x, ans, cnt;
struct edge
{
    int nxt, v, w;
} e[M << 1];

void add(int u, int v, int w)
{
    e[++num].nxt = head[u];
    e[num].v = v;
    e[num].w = w;
    head[u] = num;
}

bool bfs()
{
    for (int i = 0; i <= n; i++)
        dep[i] = 0, cur[i] = head[i], vis[i] = 0;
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
            if (w && !dep[v])
            {
                dep[v] = dep[u] + 1;
                if (!vis[v])
                    vis[v] = 1, q.push(v);
            }
        }
    }
    return dep[n];
}

int dfs(int u, int in)
{
    if (u == n)
        return in;
    int res, out = 0;
    for (int i = cur[u]; i; i = e[i].nxt)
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
    scanf("%d%d%d", &n, &m, &x);
    for (int i = 1, u, v, w; i <= m; i++)
    {
        scanf("%d%d%d", &u, &v, &w);
        add(u, v, w), add(v, u, 0);
    }
    if (!bfs())
    {
        printf("Orz Ni Jinan Saint Cow!");
        return 0;
    }
    while (bfs())
        ans += dfs(1, 1e9);
    if (x % ans)
        cnt = x / ans + 1;
    else
        cnt = x / ans;
    printf("%d %d", ans, cnt);
    return 0;
}