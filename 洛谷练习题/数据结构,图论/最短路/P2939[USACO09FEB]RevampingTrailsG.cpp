#include <bits/stdc++.h>
using namespace std;

const int N = 5e6 + 6;
int n, m, k, head[N], num, ans = 1e9, dis[N];
bool vis[N];
struct edge
{
    int v, nxt, w;
} e[N << 1];

struct Node
{
    int id, w;
    bool operator<(const Node &cnt) const
    {
        return cnt.w < w;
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

int main()
{
    scanf("%d%d%d", &n, &m, &k);
    for (int i = 1; i <= n + n * k; i++)
        dis[i] = 1e9;
    for (int i = 1, u, v, w; i <= m; i++)
    {
        scanf("%d%d%d", &u, &v, &w);
        for (int j = 0; j <= k; j++)
        {
            add(u + j * n, v + j * n, w), add(v + j * n, u + j * n, w);
            if (j != k)
                add(u + j * n, v + (j + 1) * n, 0), add(v + j * n, u + (j + 1) * n, 0);
        }
    }
    q.push({1, 0}), dis[1] = 0;
    while (!q.empty())
    {
        int u = q.top().id;
        q.pop();
        if (vis[u])
            continue;
        vis[u] = 1;
        for (int i = head[u]; i; i = e[i].nxt)
        {
            int v = e[i].v, w = e[i].w;
            if (dis[v] > dis[u] + w)
            {
                dis[v] = dis[u] + w;
                q.push({v, dis[v]});
            }
        }
    }
    for (int i = 0; i <= k; i++)
        ans = min(ans, dis[n + n * i]);
    return printf("%d", ans), 0;
}