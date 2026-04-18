#include <bits/stdc++.h>
using namespace std;

const int N = 200;
int dep[N], cur[N], head[N], ans, T, n, s, t, a[N], h[N], num = 1, tot;
bool vis[N];
struct edge
{
    int w, v, nxt;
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
    for (int i = s; i <= t; i++)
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
    scanf("%d", &T);
    while (T--)
    {
        tot = 0, num = 1, ans = 0;
        memset(cur, 0, sizeof(cur));
        memset(head, 0, sizeof(head));
        memset(e, 0, sizeof(e));
        memset(a, 0, sizeof(a));
        memset(h, 0, sizeof(h));
        scanf("%d", &n);
        s = 0, t = n * 2 + 1;
        for (int i = 1; i <= n; i++)
        {
            scanf("%d", &a[i]);
            if (a[i])
                add(i + n, t, 1), add(t, i + n, 0);
        }
        for (int i = 1; i <= n; i++)
        {
            scanf("%d", &h[i]);
            if ((a[i] && !h[i]) || !a[i])
                add(s, i, 1), add(i, s, 0), tot++;
        }
        for (int i = 1; i <= n; i++)
            for (int j = 1, x; j <= n; j++)
            {
                scanf("%d", &x);
                if (x || i == j)
                    add(i, j + n, 1), add(j + n, i, 0);
            }
        while (bfs())
            ans += dfs(s, 1e9);
        if (ans >= tot)
            printf("^_^\n");
        else
            printf("T_T\n");
    }
    return 0;
}