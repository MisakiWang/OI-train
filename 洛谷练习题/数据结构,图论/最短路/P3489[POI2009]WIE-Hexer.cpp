#include <cstdio>
#include <iostream>
#include <queue>
#define P pair<pair<int, int>, int>
#define mkp(a, b, c) make_pair(make_pair(a, b), c)
using namespace std;

const int maxn = 2e2 + 10;
const int maxm = 3e3 + 10;
const int maxs = (1 << 14);
int n, m, p, k, w, q, tmp, u, v, t, dis[maxn][maxs], kill[maxn], head[maxm << 1], num;
bool vis[maxn][maxs];
priority_queue<P, vector<P>, greater<P>> q1;
struct edge
{
    int v, day, ms, nxt;
} e[maxm << 1];

void add(int u, int v, int day, int ms)
{
    e[++num].nxt = head[u];
    e[num].v = v;
    e[num].day = day;
    e[num].ms = ms;
    head[u] = num;
}

int Dijkstra()
{
    for (int i = 1; i <= n; i++)
        for (int j = 0; j < (1 << p); j++)
            dis[i][j] = 2e9, vis[i][j] = 0;
    dis[1][kill[1]] = 0;
    q1.push(mkp(0, 1, kill[1]));
    while (!q1.empty())
    {
        int u = q1.top().first.second, sta = q1.top().second;
        q1.pop();
        if (vis[u][sta])
            continue;
        vis[u][sta] = 1;
        for (int i = head[u]; i; i = e[i].nxt)
        {
            int v = e[i].v, d = e[i].day, st = e[i].ms;
            if ((sta & st) != st)
                continue;
            int nsta = sta | kill[v];
            if (dis[v][nsta] > dis[u][sta] + d)
            {
                dis[v][nsta] = dis[u][sta] + d;
                if (!vis[v][nsta])
                    q1.push(mkp(dis[v][nsta], v, nsta));
            }
        }
    }
    int ans = 2e9;
    for (int i = 0; i < (1 << p); i++)
        if (dis[n][i] < ans)
            ans = dis[n][i];
    if (ans == 2e9)
        return -1;
    return ans;
}

int main()
{
    scanf("%d%d%d%d", &n, &m, &p, &k);
    for (int i = 1; i <= k; i++)
    {
        scanf("%d%d", &w, &q);
        for (int j = 1; j <= q; j++)
        {
            scanf("%d", &tmp);
            kill[w] |= (1 << (tmp - 1));
        }
    }
    for (int i = 1; i <= m; i++)
    {
        scanf("%d%d%d", &u, &v, &t);
        int s, tot = 0;
        scanf("%d", &s);
        for (int j = 1; j <= s; j++)
        {
            scanf("%d", &tmp);
            tot = tot | (1 << (tmp - 1));
        }
        add(u, v, t, tot), add(v, u, t, tot);
    }
    printf("%d", Dijkstra());
    return 0;
}