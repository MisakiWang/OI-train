#include <bits/stdc++.h>
using namespace std;

const int N = 101;
const int M = 1000001;
int dfn[N], low[N], head[N], n, m, tot, num, dp[N][501], dis[N], hd[N], tim, belong[N], w[N], v[N], wei[N], ru[N];
bool vis[N];
stack<int> s;

struct edge
{
    int u, v, nxt;
} e[M], te[M];

void add1(int u, int v)
{
    e[++num].nxt = head[u];
    e[num].v = v;
    e[num].u = u;
    head[u] = num;
}

void add2(int u, int v)
{
    te[++num].nxt = hd[u];
    te[num].v = v;
    te[num].u = u;
    hd[u] = num;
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
        int k;
        tot++;
        do
        {
            k = s.top();
            s.pop();
            vis[k] = 0;
            belong[k] = tot;
            dis[tot] += v[k];
            wei[tot] += w[k];
        } while (k != x);
    }
}

void tdp(int x)
{
    for (int i = wei[x]; i <= m; i++)
        dp[x][i] = dis[x];
    for (int i = hd[x]; i; i = te[i].nxt)
    {
        int v = te[i].v, u = x;
        tdp(v);
        for (int j = m - wei[u]; j >= 0; j--)
            for (int k = 0; k <= j; k++)
                dp[x][j + wei[u]] = max(dp[x][j + wei[u]], dp[x][j + wei[u] - k] + dp[v][k]);
    }
}

int main()
{
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i++)
        scanf("%d", &w[i]);
    for (int i = 1; i <= n; i++)
        scanf("%d", &v[i]);
    for (int i = 1; i <= n; i++)
    {
        int a;
        scanf("%d", &a);
        if (!a)
            continue;
        add1(a, i);
    }
    for (int i = 1; i <= n; i++)
        if (!dfn[i])
            tarjan(i);
    int edge_num = num;
    num = 0;
    for (int i = 1; i <= edge_num; i++)
        if (belong[e[i].u] != belong[e[i].v])
            add2(belong[e[i].u], belong[e[i].v]), ru[belong[e[i].v]]++;
    for (int i = 1; i <= tot; i++)
        if (!ru[i])
            add2(0, i);
    tdp(0);
    printf("%d", dp[0][m]);
    return 0;
}