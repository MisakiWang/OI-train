#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 2e5 + 5;
int n, m, head[N], num, dis[N];
bool vis[N];

struct edge
{
    int v, w, nxt;
} e[N << 2];

void add(int u, int v, int w)
{
    e[++num].nxt = head[u];
    e[num].v = v;
    e[num].w = w;
    head[u] = num;
}

struct Node
{
    int id, val;
    bool operator<(const Node &x) const
    {
        return val > x.val;
    }
};

priority_queue<Node> q;

void dij(int x)
{
    for (int i = 0; i <= n; i++)
        dis[i] = 1e18;
    dis[x] = 0;
    q.push({x, 0});
    while (!q.empty())
    {
        Node u = q.top();
        q.pop();
        if (vis[u.id])
            continue;
        vis[u.id] = 1;
        for (int i = head[u.id]; i; i = e[i].nxt)
        {
            int v = e[i].v, w = e[i].w;
            if (dis[v] > dis[u.id] + w)
            {
                dis[v] = dis[u.id] + w;
                q.push({v, dis[v]});
            }
        }
    }
}

signed main()
{
    scanf("%lld%lld", &n, &m);
    for (int i = 1, u, v, w; i <= m; i++)
    {
        scanf("%lld%lld%lld", &u, &v, &w);
        add(u, v, w * 2), add(v, u, w * 2);
    }
    for (int i = 1, x; i <= n; i++)
        scanf("%lld", &x), add(0, i, x);
    dij(0);
    for (int i = 1; i <= n; i++)
        printf("%lld ", dis[i]);
    return 0;
}