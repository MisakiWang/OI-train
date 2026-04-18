#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const int inf = 0x3f3f3f3f;
struct bain
{
    ll next, v, w;
} e[100010];
ll dis[10001], n, m, b, head[10001], num, ans, d[10001], cost[10001];
bool vis[10001];
void add(ll u, ll v, ll w)
{
    e[++num].next = head[u];
    e[num].w = w;
    e[num].v = v;
    head[u] = num;
}
bool spfa(int s)
{
    memset(d, inf, sizeof(d));
    memset(vis, false, sizeof(vis));
    queue<int> q;
    q.push(1);
    vis[1] = 1;
    d[1] = 0;
    while (!q.empty())
    {
        ll u = q.front();
        q.pop();
        vis[u] = 0;
        for (int i = head[u]; i; i = e[i].next)
        {
            ll v = e[i].v, w = e[i].w;
            if (cost[v] > s)
                continue;
            if (d[u] + w < d[v])
            {
                d[v] = d[u] + w;
                if (!vis[v])
                    vis[v] = 1, q.push(v);
            }
        }
    }
    if (d[n] > b)
        return false;
    return true;
}
int main()
{
    scanf("%lld%lld%lld", &n, &m, &b);
    for (int i = 1; i <= n; i++)
        scanf("%lld", &dis[i]), cost[i] = dis[i];
    for (int i = 1; i <= m; i++)
    {
        ll u, v, w;
        scanf("%lld%lld%lld", &u, &v, &w);
        add(u, v, w), add(v, u, w);
    }
    sort(dis + 1, dis + 1 + n);
    if (!spfa(inf))
    {
        printf("AFK");
        return 0;
    }
    ll l = 1, r = n, mid;
    while (l <= r)
    {
        mid = (l + r) / 2;
        if (spfa(dis[mid]))
        {
            r = mid - 1;
            ans = dis[mid];
        }
        else
            l = mid + 1;
    }
    printf("%lld", ans);
    return 0;
}