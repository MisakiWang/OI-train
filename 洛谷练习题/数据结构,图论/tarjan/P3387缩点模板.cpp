#include <bits/stdc++.h>
using namespace std;
const int N = 1e5 + 4;
const int M = 1e5 + 5;
long long int n, m, dis[N], num, ans, head[N], low[N], dfn[N], tim, top, tot;
bool vis[N];
long long int scc[N], belong[N], from[N], to[N], dp[N];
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
void dfs(int u)
{
    if (dp[u])
        return;
    dp[u] = scc[u];
    long long int tmp = 0;
    for (int i = head[u]; i; i = e[i].next)
    {
        int v = e[i].v;
        dfs(v), tmp = max(tmp, dp[v]);
    }
    dp[u] += tmp;
    ans = max(dp[u], ans);
}
int main()
{
    int u, v;
    cin >> n >> m;
    for (int i = 1; i <= n; i++)
        cin >> dis[i];
    for (int i = 1; i <= m; i++)
    {
        cin >> from[i] >> to[i];
        add(from[i], to[i]);
    }
    for (int i = 1; i <= n; i++)
        if (!dfn[i])
            tarjan(i);
    memset(e, 0, sizeof(e));
    memset(head, 0, sizeof(head));
    num = 0;
    for (int i = 1; i <= m; i++)
    {
        if (belong[from[i]] != belong[to[i]])
            add(belong[from[i]], belong[to[i]]);
    }
    for (int i = 1; i <= tot; i++)
        dfs(i);
    cout << ans;
    return 0;
}