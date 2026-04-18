#include <bits/stdc++.h>
using namespace std;
struct bian
{
    long long next, v, c, b, e;
} w[1001];
long long had[1001], num, ans[101], sum, dis[101], s, T;
bool vis[101];
void add(long long u, long long v, long long c, long long b, long long e)
{
    w[++num].next = had[u];
    w[num].v = v;
    w[num].c = c;
    w[num].b = b;
    w[num].e = e;
    had[u] = num;
}
int spfa(int t)
{
    int head = 1, tail = 0;
    ans[++tail] = s;
    vis[s] = 1;
    dis[s] = t;
    while (head <= tail)
    {
        int u = ans[head++];
        vis[u] = 0;
        for (int i = had[u]; i != 0; i = w[i].next)
        {
            int v = w[i].v;
            if (dis[u] >= w[i].b && dis[u] + w[i].c <= w[i].e)
            {
                if (dis[v] > dis[u] + w[i].c)
                {
                    dis[v] = dis[u] + w[i].c;
                    if (!vis[v])
                    {
                        vis[v] = 1;
                        ans[++tail] = v;
                    }
                }
            }
            else
            {
                if (dis[u] < w[i].b && w[i].b + w[i].c <= w[i].e)
                {
                    if (dis[v] > w[i].b + w[i].c)
                    {
                        dis[v] = w[i].b + w[i].c;
                        if (!vis[v])
                        {
                            vis[v] = 1;
                            ans[++tail] = v;
                        }
                    }
                }
            }
        }
    }
    if (dis[T] == 1e9)
        return dis[T];
    return dis[T] - t;
}
int main()
{
    long long n, m, x, y, a, c, d, limit = 0, tot = 1e9;
    scanf("%lld%lld%lld%lld", &n, &m, &s, &T);
    for (register int i = 1; i <= m; i++)
    {
        scanf("%lld%lld%lld%lld%lld", &x, &y, &a, &c, &d);
        add(x, y, d, a, c);
        if (x == s)
            limit = max(limit, c - d);
    }
    for (int i = 0; i <= limit; ++i)
    {
        memset(ans, 0, sizeof(ans));
        memset(vis, 0, sizeof(vis));
        for (int j = 1; j <= n; j++)
            dis[j] = 1e9;
        long long sum = spfa(i);
        tot = min(tot, sum);
    }
    if (tot == 1e9)
        cout << "Impossible";
    else
        printf("%lld", tot);
    return 0;
}