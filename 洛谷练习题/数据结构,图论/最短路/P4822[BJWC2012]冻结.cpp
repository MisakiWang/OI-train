#include <bits/stdc++.h>
using namespace std;

int n, m, k, dis[2501], head[2501], num, ans = 1e9;
bool vis[2501];
struct edge
{
    int v, next, w;
} e[10000001];

void add(int u, int v, int w)
{
    e[++num].next = head[u];
    e[num].v = v;
    e[num].w = w;
    head[u] = num;
}

int main()
{
    scanf("%d%d%d", &n, &m, &k);
    for (int i = 1, u, v, w; i <= m; i++)
    {
        scanf("%d%d%d", &u, &v, &w);
        for (int j = 1; j <= k + 1; j++)
        {
            add(u + n * (j - 1), v + n * (j - 1), w), add(v + n * (j - 1), u + n * (j - 1), w);
            if (j < k + 1)
                add(u + n * (j - 1), v + n * j, w / 2), add(v + n * (j - 1), u + n * j, w / 2);
        }
    }
    for (int i = 1; i <= 2500; i++)
        dis[i] = 1e9;
    queue<int> q;
    q.push(1), dis[1] = 0, vis[1] = 1;
    while (!q.empty())
    {
        int u = q.front();
        q.pop(), vis[u] = 0;
        for (int i = head[u]; i; i = e[i].next)
        {
            int v = e[i].v, w = e[i].w;
            if (dis[u] + w < dis[v])
            {
                dis[v] = dis[u] + w;
                if (!vis[v])
                    q.push(v), vis[v] = 1;
            }
        }
    }
    for (int i = 1; i <= k + 1; i++)
        if (dis[n * i])
            ans = min(ans, dis[n * i]);
    printf("%d", ans);
    return 0;
}