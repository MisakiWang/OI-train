#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 1;
const int M = 5e5 + 5;
int head[N], dis[N], num, n, m, s, t, T;
bool vis[N];
struct edge
{
    int v, w, nxt;
} e[M << 1];
struct tim
{
    int d, tim, aft;
} a[M];

void add(int u, int v, int w)
{
    e[++num].nxt = head[u];
    e[num].v = v;
    e[num].w = w;
    head[u] = num;
}

bool cmp(tim x, tim y) { return x.tim < y.tim; }

void spfa(int x)
{
    memset(dis, 0x3f, sizeof(dis));
    queue<int> q;
    vis[x] = 1;
    dis[x] = 0;
    q.push(x);
    while (!q.empty())
    {
        int u = q.front();
        q.pop(), vis[u] = 0;
        for (int i = head[u]; i; i = e[i].nxt)
        {
            int v = e[i].v, w = e[i].w;
            if (dis[v] > dis[u] + w)
            {
                dis[v] = dis[u] + w;
                if (!vis[v])
                    vis[v] = 1, q.push(v);
            }
        }
    }
    return;
}

int main()
{
    scanf("%d%d%d%d", &n, &m, &s, &t);
    a[1].tim = 1, a[1].d = t;
    for (int i = 1, u, v, w; i <= m; i++)
    {
        scanf("%d%d%d", &u, &v, &w);
        add(u, v, w), add(v, u, w);
    }
    scanf("%d", &T);
    T++;
    spfa(s);
    for (int i = 2; i <= T; i++)
        scanf("%d%d", &a[i].tim, &a[i].d);
    sort(a + 1, a + 1 + T, cmp);
    for (int i = 2; i <= T; i++)
        a[i - 1].aft = a[i].tim;
    a[T].aft = 1e9;
    for (int i = 1; i <= T; i++)
        if (dis[a[i].d] < a[i].aft)
            return printf("%d", max(dis[a[i].d], a[i].tim)), 0;
    return printf("%d", max(dis[a[T].d], a[T].tim)), 0;
}