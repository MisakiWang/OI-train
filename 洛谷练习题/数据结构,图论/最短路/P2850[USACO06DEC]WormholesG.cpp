#include <bits/stdc++.h>
using namespace std;

int head[5001], dis[5001], num, t, n, m, k, tot[5001];
bool vis[5001];
struct edge
{
    int v, w, next;
} e[100001];

void add(int u, int v, int w)
{
    e[++num].next = head[u];
    e[num].v = v;
    e[num].w = w;
    head[u] = num;
}

bool spfa(int x)
{
    queue<int> q;
    vis[x] = 1, dis[x] = 0, tot[x]++;
    q.push(x);
    while (!q.empty())
    {
        int u = q.front();
        q.pop(), vis[u] = 0;
        for (int i = head[u]; i; i = e[i].next)
        {
            int v = e[i].v;
            if (dis[u] + e[i].w < dis[v])
            {
                dis[v] = e[i].w + dis[u];
                if (!vis[v])
                {
                    q.push(v), vis[v] = 1;
                    tot[v]++;
                }
                if (tot[v] > n)
                    return true;
            }
        }
    }
    return false;
}

int main()
{
    scanf("%d", &t);
    while (t--)
    {
        memset(e, 0, sizeof(e));
        memset(tot, 0, sizeof(tot));
        memset(vis, false, sizeof(vis));
        memset(head, 0, sizeof(head));
        num = 0;
        scanf("%d%d%d", &n, &m, &k);
        for (int i = 1; i <= n; i++)
            dis[i] = 1e9;
        for (int i = 1, u, v, w; i <= m; i++)
        {
            scanf("%d%d%d", &u, &v, &w);
            add(u, v, w), add(v, u, w);
        }
        for (int i = 1, u, v, w; i <= k; i++)
        {
            scanf("%d%d%d", &u, &v, &w);
            add(u, v, -w);
        }
        if (spfa(1))
            printf("YES\n");
        else
            printf("NO\n");
    }
    return 0;
}