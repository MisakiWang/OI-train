#include <bits/stdc++.h>
using namespace std;

const int N = 1e6 + 5;
int head[N], dis[N], n, num, m, k, x, y, ans = 1e9;
bool vis[N];

struct edge
{
    int v, w, next;
} e[N << 3];

void add(int u, int v, int w)
{
    e[++num].next = head[u];
    e[num].v = v;
    e[num].w = w;
    head[u] = num;
}

struct node
{
    int id, dis;
    bool operator<(const node &x) const
    {
        return x.dis < dis;
    }
};

int main()
{
    scanf("%d%d%d", &n, &m, &k);
    scanf("%d%d", &x, &y);
    for (int i = 1, u, v, w; i <= m; i++)
    {
        scanf("%d%d%d", &u, &v, &w);
        for (int j = 0; j <= k; j++)
        {
            add(u + n * j, v + n * j, w), add(v + n * j, u + n * j, w);
            if (j < k)
                add(u + n * j, v + n * (j + 1), 0), add(v + n * j, u + n * (j + 1), 0);
        }
    }
    memset(dis, 0x7f, sizeof(dis));
    dis[x] = 0;
    priority_queue<node> q;
    q.push(node{x, 0});
    while (!q.empty())
    {
        node u = q.top();
        q.pop();
        if (vis[u.id])
            continue;
        vis[u.id] = 1;
        for (int i = head[u.id]; i; i = e[i].next)
        {
            int v = e[i].v, w = e[i].w;
            if (dis[v] > dis[u.id] + w)
            {
                dis[v] = dis[u.id] + w;
                q.push(node{v, dis[v]});
            }
        }
    }
    for (int i = 0; i <= k; i++)
        ans = min(ans, dis[y + n * i]);
    printf("%d", ans);
    return 0;
}