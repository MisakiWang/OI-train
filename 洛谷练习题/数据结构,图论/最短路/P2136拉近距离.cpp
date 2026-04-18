#include <bits/stdc++.h>
using namespace std;

int n, m, s, t, w, num, head[10001], tot[10001], ans[10001], dis[10001];
bool vis[10001];
struct edge
{
    int v, w, next;
} e[80001];

void add(int u, int v, int w)
{
    e[++num].next = head[u];
    e[num].v = v;
    e[num].w = w;
    head[u] = num;
}

bool spfa(int x)
{
    memset(dis, 0x3f, sizeof(dis));
    memset(vis, false, sizeof(vis));
    memset(tot, 0, sizeof(tot));
    queue<int> q;
    q.push(x);
    vis[x] = tot[x] = 1, dis[x] = 0;
    while (!q.empty())
    {
        int u = q.front();
        vis[u] = 0, q.pop();
        for (int i = head[u]; i; i = e[i].next)
        {
            int v = e[i].v, w = e[i].w;
            if (dis[v] > dis[u] + w)
            {
                dis[v] = dis[u] + w;
                if (!vis[v])
                {
                    tot[v]++;
                    q.push(v);
                    if (tot[v] == n + 1)
                        return false;
                }
            }
        }
    }
    ans[x] = dis[n - x + 1];
    return true;
}

int main()
{
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= m; i++)
    {
        scanf("%d%d%d", &s, &t, &w);
        add(s, t, -w);
    }
    if (spfa(1))
    {
        spfa(n);
        printf("%d", min(ans[1], ans[n]));
    }
    else
        printf("Forever love");
    return 0;
}