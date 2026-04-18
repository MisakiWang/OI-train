#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 5;
const int M = 5e5 + 5;

int n, m, tim, belong[N], head[N], low[N], dfn[N], ans, num, tot, ru[N];
bool vis[N], used[N];
stack<int> s;

struct edge
{
    int nxt, v, u;
} e[M << 1];

void add(int u, int v)
{
    e[++num].nxt = head[u];
    e[num].v = v;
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
    if (dfn[x] == low[x])
    {
        tot++;
        int k;
        do
        {
            k = s.top();
            s.pop();
            vis[k] = 0;
            belong[k] = tot;
        } while (k != x);
    }
}

int main()
{
    scanf("%d%d", &n, &m);
    for (int i = 1, u, v; i <= m; i++)
    {
        scanf("%d%d", &u, &v);
        add(u, v);
    }
    for (int i = 1; i <= n; i++)
        if (!dfn[i])
            tarjan(i);
    for (int i = 1; i <= n; i++)
        for (int j = head[i]; j; j = e[j].nxt)
        {
            int u = i, v = e[j].v;
            if (belong[u] != belong[v])
                ru[belong[v]]++;
        }
    for (int i = 1; i <= tot; i++)
        if (!ru[i])
            ans++;
    printf("%d", ans);
    return 0;
}