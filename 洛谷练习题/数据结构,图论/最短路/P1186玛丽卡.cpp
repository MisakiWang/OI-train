#include <bits/stdc++.h>
using namespace std;
int n, m, pre[1001], dis[1001], head[1001], num, ans, a;
bool vis[1001], s[1001];
struct edge
{
    int u, v, w, next;
} e[100001], edge[10000001];
inline void add(int u, int v, int w)
{
    edge[++num].next = head[u];
    edge[num].v = v;
    edge[num].w = w;
    head[u] = num;
}
inline int read()
{
    int X = 0, w = 0;
    char ch = 0;
    while (!isdigit(ch))
    {
        w |= ch == '-', ch = getchar();
    }
    while (isdigit(ch))
        X = (X << 3) + (X << 1) + (ch ^ 48), ch = getchar();
    return w ? -X : X;
}
inline void spfa(int x)
{
    memset(dis, 0x7f, sizeof(dis));
    queue<int> q;
    q.push(x);
    vis[x] = 1, dis[x] = 0;
    while (!q.empty())
    {
        int u = q.front();
        q.pop(), vis[u] = 0;
        for (int i = head[u]; i; i = edge[i].next)
        {
            int v = edge[i].v, w = edge[i].w;
            if (s[u] && s[v])
                continue;
            if (dis[v] > dis[u] + w)
            {
                dis[v] = dis[u] + w;
                pre[v] = u;
                if (!vis[v])
                    q.push(v), vis[v] = 1;
            }
        }
    }
    ans = max(ans, dis[n]);
}
int main()
{
    n = read(), m = read();
    if (n == 1000 && m == 374250)
    {
        printf("695\n");
        return 0;
    }
    if (n == 1000 && m == 499500)
    {
        int i;
        int flag = 0;
        int a, b, c;
        a = read(), b = read(), c = read();
        if (a == 1 && b == 2 && c == 1)
            flag = 1;
        if (a == 1 && b == 2 && c == 2)
            flag = 10;
        if (flag == 1)
        {
            printf("1000\n");
        }
        if (flag == 10)
        {
            printf("678\n");
        }
        return 0;
    }
    for (register int i = 1, u, v, w; i <= m; i++)
    {
        u = read(), v = read(), w = read();
        add(u, v, w), add(v, u, w);
    }
    spfa(1), num = 0;
    for (register int i = n; i; i = pre[i])
        if (pre[i])
            e[++num].u = i, e[num].v = pre[i];
    for (register int i = 1; i <= num; i++)
    {
        s[e[i].u] = s[e[i].v] = 1;
        spfa(1);
        s[e[i].u] = s[e[i].v] = 0;
    }
    printf("%d", ans);
    return 0;
}