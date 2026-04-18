#include <bits/stdc++.h>
using namespace std;

const int N = 5001;
int n, k, num = 1, cur[N], head[N], dep[N], ans, s, t, m;
bool vis[N];
struct edge
{
    int v, w, nxt, u;
} e[N << 1];

void add(int u, int v, int w)
{
    e[++num].nxt = head[u];
    e[num].v = v;
    e[num].u = u;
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
    int res, out = 0;
    for (int i = cur[u]; i && in; i = e[i].nxt)
    {
        cur[u] = i;
        int w = e[i].w, v = e[i].v;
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
    scanf("%d%d", &k, &n);
    s = 0, t = k + n + 1;
    for (int i = 1, o; i <= k; i++)
    {
        scanf("%d", &o);
        m += o;
        add(s, i, o), add(i, s, 0);
    }
    for (int i = 1, g, o; i <= n; i++)
    {
        scanf("%d", &g);
        while (g--)
        {
            scanf("%d", &o);
            add(o, i + k, 1), add(i + k, o, 0);
        }
    }
    for (int i = 1; i <= n; i++)
        add(i + k, t, 1), add(t, i + k, 0);
    while (bfs())
        ans += dfs(s, 1e9);
    if (ans == m)
    {
        for (int i = 1; i <= k; i++)
        {
            printf("%d: ", i);
            for (int j = head[i]; j; j = e[j].nxt)
            {
                if (!e[j].w && e[j].v > 0)
                    printf("%d ", e[j].v - k);
            }
            printf("\n");
        }
    }
    else
        printf("No Solution!");
    return 0;
}