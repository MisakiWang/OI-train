#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 1e5 + 3;
int n, m, a[N], v[N], x[N], y[N], w[N], num = 1, s, t, head[N], dep[N], cur[N], ans, sum;
bool vis[N];

struct edge
{
    int v, nxt, w;
} e[200010];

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
        cur[i] = head[i], vis[i] = 0, dep[i] = 0;
    queue<int> q;
    q.push(s);
    dep[s] = 1;
    vis[s] = 1;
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

signed dfs(int u, int in)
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
    if (out == 0)
        dep[u] = 0;
    return out;
}

signed main()
{
    scanf("%lld%lld", &n, &m);
    for (int i = 1; i <= n; i++)
        scanf("%lld%lld", &a[i], &v[i]);
    for (int i = 1; i <= m; i++)
        scanf("%lld%lld%lld", &x[i], &y[i], &w[i]), sum += w[i];
    int cnt = v[1];
    for (int i = 1; i <= m; i++)
        if (x[i] == 1 || y[i] == 1)
            cnt += w[i];
    s = 0, t = n + m + 1;
    cnt = min(cnt, a[1]);
    for (int i = 1; i <= m; i++)
        add(s, i, w[i]), add(i, s, 0);
    for (int i = 1; i <= m; i++)
    {
        if (x[i] == y[i])
            add(i, x[i] + m, w[i]), add(x[i] + m, i, 0);
        else
        {
            add(i, x[i] + m, w[i]), add(x[i] + m, i, 0);
            add(i, y[i] + m, w[i]), add(y[i] + m, i, 0);
        }
    }
    for (int i = 1; i <= n; i++)
    {
        if (i == 1)
            add(i + m, t, cnt - v[1]), add(t, i + m, 0);
        else
        {
            if (min(cnt - 1 - v[i], a[i] - v[i]) < 0)
            {
                printf("NO");
                return 0;
            }
            add(i + m, t, min(cnt - 1 - v[i], a[i] - v[i])), add(t, i + m, 0);
        }
    }

    while (bfs())
        ans += dfs(s, 1e18);
    if (sum == ans)
        printf("YES");
    else
        printf("NO");
}