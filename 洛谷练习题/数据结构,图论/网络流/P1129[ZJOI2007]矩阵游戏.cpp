#include <bits/stdc++.h>
using namespace std;

const int N = 40001;
int head[N], dep[N], n, ans, T, a[201][201], num = 1, tot, cur[N], s, t;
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
    for (int i = s; i <= t; i++)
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
    scanf("%d", &T);
    while (T--)
    {
        memset(a, 0, sizeof(a));
        memset(e, 0, sizeof(e));
        memset(head, 0, sizeof(head));
        num = 1;
        ans = 0;
        scanf("%d", &n);
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n; j++)
                scanf("%d", &a[i][j]), tot += a[i][j];
        if (tot < n)
        {
            printf("No\n");
            continue;
        }
        s = 0, t = n * 2 + 1;
        for (int i = 1; i <= n; i++)
            add(s, i, 1), add(i, s, 0), add(i + n, t, 1), add(t, i + n, 0);
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= n; j++)
                if (a[i][j])
                    add(i, j + n, 1e9), add(j + n, i, 0);
        while (bfs())
            ans += dfs(s, 1e9);
        if (ans >= n)
            printf("Yes\n");
        else
            printf("No\n");
    }
    return 0;
}