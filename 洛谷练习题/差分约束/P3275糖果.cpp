#include <bits/stdc++.h>
using namespace std;
struct bian
{
    int next, v, w;
} b[600020];
int head[300001], num, tot[300001], dis[300001], n, k;
bool vis[300001];
void add(int u, int v, int w)
{
    b[++num].next = head[u];
    b[num].v = v;
    b[num].w = w;
    head[u] = num;
}
int main()
{
    scanf("%d%d", &n, &k);
    for (int i = 1; i <= k; i++)
    {
        int u, v, a;
        scanf("%d%d%d", &a, &u, &v);
        if (a % 2 == 0)
            if (u == v)
            {
                printf("-1");
                return 0;
            }
        if (a == 1)
            add(u, v, 0), add(v, u, 0);
        if (a == 2)
            add(u, v, 1);
        if (a == 3)
            add(v, u, 0);
        if (a == 4)
            add(v, u, 1);
        if (a == 5)
            add(u, v, 0);
    }
    for (int i = n; i >= 1; i--)
        add(0, i, 1);
    long long ans = 0;
    queue<int> q;
    q.push(0);
    vis[0] = 1, dis[0] = 0;
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        vis[u] = 0;
        for (int i = head[u]; i; i = b[i].next)
        {
            int v = b[i].v, w = b[i].w;
            if (dis[v] < dis[u] + w)
            {
                dis[v] = dis[u] + w;
                if (!vis[v])
                {
                    vis[v] = 1;
                    q.push(v);
                    tot[v]++;
                    if (tot[v] == n + 1)
                    {
                        printf("-1");
                        return 0;
                    }
                }
            }
        }
    }
    for (int i = 1; i <= n; i++)
        ans += dis[i];
    printf("%lld", ans);
    return 0;
}