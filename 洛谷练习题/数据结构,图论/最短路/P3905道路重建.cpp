#include <bits/stdc++.h>
using namespace std;

struct Node
{
    int id, w;
    bool operator<(const Node &a) const
    {
        return a.w < w;
    }
};
priority_queue<Node> q;

const int N = 1e2 + 5;
int n, m, k, a[N][N], mp[N][N], s, t, dis[N];
bool vis[N];

struct edge
{
    int v, nxt, w;
} e[N << 1];

int main()
{
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i++)
        dis[i] = 1e9;
    for (int i = 1, u, v, w; i <= m; i++)
        scanf("%d%d%d", &u, &v, &w), a[u][v] = a[v][u] = w;
    scanf("%d", &k);
    for (int i = 1, u, v; i <= k; i++)
        scanf("%d%d", &u, &v), mp[u][v] = mp[v][u] = a[u][v];
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            if (a[i][j] && !mp[i][j])
                mp[i][j] = -1;
    scanf("%d%d", &s, &t);
    dis[s] = 0;
    q.push((Node){s, 0});
    while (!q.empty())
    {
        int u = q.top().id;
        q.pop();
        if (vis[u])
            continue;
        vis[u] = 1;
        for (int i = 1; i <= n; i++)
            if (mp[u][i] != 0 && !vis[i])
            {
                int v = i, w = mp[u][i];
                if (mp[u][i] != -1)
                {
                    if (dis[v] > dis[u] + w)
                    {
                        dis[v] = dis[u] + w;
                        q.push((Node){v, dis[v]});
                    }
                }
                else
                    dis[v] = dis[u], q.push((Node){v, dis[v]});
            }
    }
    return printf("%d", dis[t]), 0;
}