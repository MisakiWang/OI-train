#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 3e5 + 5;
int n, m, s, dis[N], pre[N], head[N], num, sum, ans[N], tot;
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

struct Node
{
    int id, dis;
    bool operator<(const Node &cnt) const
    {
        return dis > cnt.dis;
    }
};
priority_queue<Node> q;

signed main()
{
    scanf("%lld%lld", &n, &m);
    for (int i = 1, u, v, w; i <= m; i++)
    {
        scanf("%lld%lld%lld", &u, &v, &w);
        add(u, v, w), add(v, u, w);
    }
    scanf("%lld", &s);
    for (int i = 1; i <= n; i++)
        dis[i] = 1e15, vis[i] = 0;
    Node x = {s, 0};
    dis[s] = 0;
    q.push(x);
    while (!q.empty())
    {
        Node now = q.top();
        q.pop();
        int u = now.id;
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
    for (int i = 1; i <= n; i++)
    {
        if (i == s)
            continue;
        sum += e[pre[i]].w;
        ans[++tot] = pre[i];
    }
    sort(ans + 1, ans + 1 + tot);
    printf("%lld\n", sum);
    for (int i = 1; i <= tot; i++)
        printf("%lld ", (ans[i] + 1) / 2);
    return 0;
}