#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N = 1e5 + 4;
const int M = 1e5 + 5;
int n, m, dis[N], num, ans, head[N], low[N], dfn[N], tim, top, tot;
int scc[N], belong[N], from[N], to[N], dp[N];
bool vis[N];
stack<int> s;

struct edge
{
    int next, v, u;
} e[M << 1];

void add(int u, int v)
{
    e[++num].next = head[u];
    e[num].v = v;
    e[num].u = u;
    head[u] = num;
}

int tarjan(int x)
{
    low[x] = dfn[x] = ++tim;
    s.push(x);
    vis[x] = 1;
    for (int i = head[x]; i; i = e[i].next)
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
            scc[tot] += dis[k];
            belong[k] = tot;
        } while (k != x);
    }
}