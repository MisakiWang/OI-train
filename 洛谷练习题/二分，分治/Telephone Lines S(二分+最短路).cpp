#include <bits/stdc++.h>
using namespace std;
int ans, n, p, k;
int d[20010];
struct bain
{
    int next, v, w;
} b[20020];
int head[20020], num, dis[2001];
bool vis[2001];
void add(int u, int v, int w)
{
    b[++num].next = head[u];
    b[num].v = v;
    b[num].w = w;
    head[u] = num;
}
bool spfa(int s)
{
    for (int i = 1; i <= n; i++)
        dis[i] = 1e9;
    queue<int> q;
    q.push(1);
    vis[1] = 1, dis[1] = 0;
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        vis[u] = 0;
        for (int i = head[u]; i; i = b[i].next)
        {
            int v = b[i].v, w = b[i].w;
            if (w > d[s])
                w = 1;
            else
                w = 0;
            if (dis[v] > dis[u] + w)
            {
                dis[v] = dis[u] + w;
                if (!vis[v])
                {
                    vis[v] = 1;
                    q.push(v);
                }
            }
        }
    }
    if (dis[n] <= k)
        return true;
    return false;
}
int main()
{
    freopen("phone.in", "r", stdin);
    freopen("phone.out", "w", stdout);
    scanf("%d%d%d", &n, &p, &k);
    for (int i = 1; i <= p; i++)
    {
        int u, v, w;
        scanf("%d%d%d", &u, &v, &w);
        d[i] = w;
        add(u, v, w), add(v, u, w);
    }
    sort(d + 1, d + 1 + p);
    int l = 0, r = p, mid, ans = -1;
    while (l <= r)
    {
        mid = (l + r) / 2;
        if (spfa(mid))
        {
            r = mid - 1;
            ans = d[mid];
        }
        else
            l = mid + 1;
    }
    if (mid <= k)
        printf("0");
    else
        printf("%d", ans);
    return 0;
}
//5 7 1 1 2 5 3 1 4 2 4 8 3 2 3 5 2 9 3 4 7 4 5 6