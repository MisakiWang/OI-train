#include <bits/stdc++.h>
using namespace std;

int head[100001], num, n, m, dis[100001], ans;
bool vis[100001];
pair<int, int> f[200001];
struct edge
{
    int v, next;
} e[200001];

void add(int u, int v)
{
    e[++num].next = head[u];
    e[num].v = v;
    head[u] = num;
}

int main()
{
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= m; i++)
    {
        int u, v;
        scanf("%d%d", &u, &v);
        dis[u]++, dis[v]++;
        f[i].first = u, f[i].second = v;
    }
    for (int i = 1; i <= m; i++)
    {
        int u = f[i].first, v = f[i].second;
        if (dis[u] > dis[v] || (dis[u] == dis[v] && u > v))
            swap(u, v);
        add(u, v);
    }
    for (int i = 1; i <= n; i++)
    {
        for (int j = head[i]; j; j = e[j].next)
            vis[e[j].v] = 1;
        for (int j = head[i]; j; j = e[j].next)
            for (int k = head[e[j].v]; k; k = e[k].next)
                if (vis[e[k].v])
                    ans++;
        for (int j = head[i]; j; j = e[j].next)
            vis[e[j].v] = 0;
    }
    printf("%d", ans);
    return 0;
}