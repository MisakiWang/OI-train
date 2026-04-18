#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 5;
const int M = 3e5 + 5;
int n, m, tot, num, belong[N], dfn[N], low[N], dis[N], tim, sum[N], head[N], a[N];
bool vis[N], used[N];
stack<int> s;
struct edge
{
    int u, v, nxt;
} e[M << 1];

void add(int u, int v)
{
    e[++num].nxt = head[u];
    e[num].v = v;
    e[num].u = u;
    head[u] = num;
}

void tarjan(int x)
{
    low[x] = dfn[x] = ++tim;
    s.push(x);
    vis[x] = 1;
    for (int i = head[x]; i; i = e[i].nxt)
    {
        int v = e[i].v;
        if (!dfn[v])
        {
            tarjan(v);
            low[x] = min(low[x], low[v]);
        }
        else if (vis[v])
            low[x] = min(low[x], dfn[v]);
    }
    if (low[x] == dfn[x])
    {
        ++tot;
        int k, minn = 1e9;
        do
        {
            k = s.top();
            s.pop();
            vis[k] = 0;
            belong[k] = tot;
            if (dis[k] == minn)
                sum[tot]++;
            if (dis[k] < minn)
            {
                minn = dis[k];
                sum[tot] = 1;
                a[tot] = minn;
            }
        } while (k != x);
    }
}

int main()
{
    scanf("%d", &n);
    for (int i = 1; i <= n; i++)
        scanf("%d", &dis[i]);
    scanf("%d", &m);
    for (int i = 1, u, v; i <= m; i++)
    {
        scanf("%d%d", &u, &v);
        add(u, v);
    }
    for (int i = 1; i <= n; i++)
        if (!dfn[i])
            tarjan(i);
    int ans = 0, cnt = 1;
    for (int i = 1; i <= tot; i++)
    {
        ans += a[i];
        cnt *= sum[i];
    }
    printf("%d %d", ans, cnt);
    return 0;
}