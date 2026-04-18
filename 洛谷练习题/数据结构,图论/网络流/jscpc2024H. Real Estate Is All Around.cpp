#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 10001;
const int inf = 1e9;
int T, n, s, t, head[N], cur[N], num = 1, dis[N], cost;
bool vis[N];

struct edge
{
    int nxt, v, w, cost;
} e[N << 1];

void add(int u, int v, int w, int cost)
{
    e[++num].nxt = head[u];
    e[num].v = v;
    e[num].w = w;
    e[num].cost = cost;
    head[u] = num;
}

bool spfa()
{
    for (int i = s; i <= t; i++)
        cur[i] = head[i], vis[i] = 0, dis[i] = 1e9;
    dis[s] = 0, vis[s] = 1;
    queue<int> q;
    q.push(s);
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        vis[u] = 0;
        for (int i = head[u]; i; i = e[i].nxt)
        {
            int v = e[i].v, w = e[i].w;
            if (dis[v] > dis[u] + e[i].cost && w)
            {
                dis[v] = dis[u] + e[i].cost;
                if (!vis[v])
                    q.push(v), vis[v] = 1;
            }
        }
    }
    return dis[t] != 1e9;
}

int dfs(int u, int in)
{
    if (u == t)
    {
        vis[t] = 1;
        return in;
    }
    int out = 0, res;
    vis[u] = 1;
    for (int i = cur[u]; i && in; i = e[i].nxt)
    {
        cur[u] = i;
        int v = e[i].v, w = e[i].w;
        if ((!vis[v] || v == t) && w && dis[v] == dis[u] + e[i].cost)
        {
            res = dfs(v, min(in - out, w));
            cost += e[i].cost * res;
            e[i].w -= res, e[i ^ 1].w += res;
            out += res, in -= res;
            if (out == in)
                break;
        }
    }
    return out;
}

void solve()
{
    int ans = 0, sum = 0;
    memset(e, 0, sizeof(e));
    memset(head, 0, sizeof(head));
    memset(cur, 0, sizeof(cur));
    memset(vis, 0, sizeof(vis));
    memset(dis, 0, sizeof(dis));
    num = 1, cost = 0;
    scanf("%lld", &n);
    s = 0, t = 5 * n;
    for (int i = 1; i < n; i++)
    {
        add((i - 1) * 3 + 1, i * 3 + 1, inf, 0);
        add(i * 3 + 1, (i - 1) * 3 + 1, 0, 0);
        add((i - 1) * 3 + 2, i * 3 + 2, inf, 0);
        add(i * 3 + 2, (i - 1) * 3 + 2, 0, 0);
        add((i - 1) * 3 + 3, i * 3 + 3, inf, 0);
        add(i * 3 + 3, (i - 1) * 3 + 3, 0, 0);
    }
    int id = 3 * n;
    for (int i = 1, x; i <= n; i++)
    {
        int op = 0;
        scanf("%lld", &op);
        if (op == 1)
        {
            scanf("%lld", &x);
            id++, sum += x;
            add(s, id, 1, 0);
            add(id, s, 0, 0);
            add(id, (i - 1) * 3 + 1, 1, 1);
            add((i - 1) * 3 + 1, id, 0, -1);
            add(id, (i - 1) * 3 + 2, 1, ceil(x / 10.0));
            add((i - 1) * 3 + 2, id, 0, -ceil(x / 10.0));
            add(id, (i - 1) * 3 + 3, 1, 0);
            add((i - 1) * 3 + 3, id, 0, 0);
            add(id, t, 1, x);
            add(t, id, 0, -x);
        }
        else
        {
            add((i - 1) * 3 + 1, t, 1, 0);
            add(t, (i - 1) * 3 + 1, 0, 0);
            add((i - 1) * 3 + 2, t, 1, 0);
            add(t, (i - 1) * 3 + 2, 0, 0);
            add((i - 1) * 3 + 3, t, 1, 0);
            add(t, (i - 1) * 3 + 3, 0, 0);
        }
    }
    while (spfa())
    {
        vis[t] = 1;
        while (vis[t])
        {
            memset(vis, 0, sizeof(vis));
            ans += dfs(s, 1e9);
        }
    }
    printf("%lld\n", sum - cost);
}

signed main()
{
    scanf("%lld", &T);
    while (T--)
        solve();
    return 0;
}