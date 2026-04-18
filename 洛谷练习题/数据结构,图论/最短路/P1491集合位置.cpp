#include <bits/stdc++.h>
using namespace std;

const int N = 201;
int head[N], n, m, num, pre[N], id;
double dis[N], ans = 1e9;
bool vis[N], used[N];
struct edge
{
    int v, nxt;
    double w;
} e[100001];

struct dis
{
    int x, y;
} d[N];

double ji(int a, int b) { return sqrt((d[a].x - d[b].x) * (d[a].x - d[b].x) + (d[a].y - d[b].y) * (d[a].y - d[b].y)); }

void add(int u, int v, double w)
{
    e[++num].nxt = head[u];
    e[num].v = v;
    e[num].w = w;
    head[u] = num;
}

void spfa(int x)
{
    memset(vis, 0, sizeof(vis));
    for (int i = 1; i <= n; i++)
        dis[i] = 1e9;
    queue<int> q;
    q.push(x);
    vis[x] = 1;
    dis[x] = 0;
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        vis[u] = 0;
        for (int i = head[u]; i; i = e[i].nxt)
        {
            if (i == id)
                continue;
            int v = e[i].v;
            double w = e[i].w;
            if (dis[v] > dis[u] + w)
            {
                dis[v] = dis[u] + w;
                if (!id)
                    pre[v] = u;
                if (!vis[v])
                    vis[v] = 1, q.push(v);
            }
        }
    }
}

int main()
{
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i++)
        scanf("%d%d", &d[i].x, &d[i].y);
    for (int i = 1, u, v; i <= m; i++)
    {
        scanf("%d%d", &u, &v);
        add(u, v, ji(u, v)), add(v, u, ji(u, v));
    }
    spfa(1);
    int x = n;
    while (pre[x])
    {
        for (int i = head[pre[x]]; i; i = e[i].nxt)
            if (e[i].v == x)
                id = i;
        spfa(1);
        ans = min(ans, dis[n]);
        x = pre[x];
    }
    if (ans != 1e9)
        printf("%.2lf", ans);
    else
        printf("-1");
    return 0;
}