#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 3e5 + 5;
int n, m, k, dis[N], ans[N], head[N], tot, num, pre[N];
bool vis[N];
struct edge
{
    int v, nxt, w;
} e[N << 1];

struct Node
{
    int id, dis;
    bool operator<(const Node &cnt) const
    {
        return dis > cnt.dis;
    }
};
priority_queue<Node> q;

void add(int u, int v, int w)
{
    e[++num].nxt = head[u];
    e[num].v = v;
    e[num].w = w;
    head[u] = num;
}

void dj(int x)
{
    for (int i = 1; i <= n; i++)
        dis[i] = 1e18, vis[i] = 0;
    Node now = {x, 0};
    dis[x] = 0;
    q.push(now);
    while (!q.empty())
    {
        Node o = q.top();
        q.pop();
        int u = o.id;
        if (vis[u])
            continue;
        vis[u] = 1;
        for (int i = head[u]; i; i = e[i].nxt)
        {
            int v = e[i].v, w = e[i].w;
            if (dis[v] > dis[u] + w)
            {
                dis[v] = dis[u] + w;
                Node nxt = {v, dis[v]};
                q.push(nxt);
                pre[v] = i;
            }
            if (dis[v] == dis[u] + w && w < e[pre[v]].w)
                pre[v] = i;
        }
    }
    memset(vis, 0, sizeof(vis));
    return;
}

void dfs(int x, int fa)
{
}

signed main()
{
    scanf("%d%d%d", &n, &m, &k);
    for (int i = 1, u, v, w; i <= m; i++)
    {
        scanf("%d%d%d", &u, &v, &w);
        add(u, v, w), add(v, u, w);
    }
    dj(1);
}