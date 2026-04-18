#include <bits/stdc++.h>
using namespace std;

const int N = 20001;
const int M = 50001;
int n, m, num, tot, tim, dfn[N], low[N], cnt[N], head[N], ans;
bool vis[N];
stack<int> s;

struct edge
{
    int u, v, nxt;
} e[M];

void add(int u, int v)
{
    e[++num].nxt = head[u];
    e[num].v = v;
    e[num].u = u;
    head[u] = num;
}

void tarjan(int x)
{
    s.push(x);
    vis[x] = 1;
    low[x] = dfn[x] = ++tim;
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
            cnt[tot]++;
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
    for (int i = 1; i <= tot; i++)
        if (cnt[i] > 1)
            ans++;
    printf("%d", ans);
    return 0;
}