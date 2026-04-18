#include <bits/stdc++.h>
#define int long long
using namespace std;

int head[100001], num, n, m, d[100001], pre[100001], cnt[100001];
bool vis[100001];
struct edge
{
    int v, w, next;
} e[200001];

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
    q.push(x);
    vis[x] = 1, d[x] = 0, cnt[x]++;
    while (!q.empty())
    {
        int u = q.front();
        q.pop(), vis[u] = 0;
        for (int i = head[u]; i; i = e[i].next)
        {
            int v = e[i].v, w = e[i].w;
            if (d[v] > d[u] + w)
            {
                d[v] = d[u] + w;
                pre[v] = u;
                if (!vis[v])
                    q.push(v), vis[v] = 1, cnt[v]++;
                if (cnt[v] > n)
                    return true;
            }
        }
    }
    return false;
}

void out(int x)
{
    if (pre[x])
        out(pre[x]);
    printf("%lld ", x);
    return;
}

signed main()
{
    scanf("%lld%lld", &n, &m);
    for (int i = 1; i <= n; i++)
        d[i] = 1e15;
    for (int i = 1, u, v, w; i <= m; i++)
    {
        scanf("%lld%lld%lld", &u, &v, &w);
        add(u, v, w), add(v, u, w);
    }
    if (spfa(1))
    {
        printf("-1");
        return 0;
    }
    if (d[n] == 1e15)
    {
        printf("-1");
        return 0;
    }
    out(n);
    return 0;
}