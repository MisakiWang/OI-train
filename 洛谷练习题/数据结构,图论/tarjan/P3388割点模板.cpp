#include <bits/stdc++.h>
using namespace std;
int head[200001], dfn[100001], low[100001], num, cnt, tot;
bool cut[100001];
struct bian
{
    int next, v;
} b[200001];
void add(int u, int v)
{
    b[++num].next = head[u];
    b[num].v = v;
    head[u] = num;
}
void tarjan(int u, int fa)
{
    dfn[u] = low[u] = ++cnt;
    int c = 0;
    for (int i = head[u]; i; i = b[i].next)
    {
        int v = b[i].v;
        if (!dfn[v])
        {
            tarjan(v, fa);
            low[u] = min(low[u], low[v]);
            if (low[v] >= dfn[u] && u != fa)
                cut[u] = 1;
            if (u == fa)
                c++;
        }
        low[u] = min(low[u], dfn[v]);
    }
    if (c >= 2 && u == fa)
        cut[u] = 1;
}
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; i++)
    {
        int u, v;
        cin >> u >> v;
        add(u, v), add(v, u);
    }
    for (int i = 1; i <= n; i++)
        if (!dfn[i])
            tarjan(i, i);
    for (int i = 1; i <= n; i++)
        if (cut[i])
            tot++;
    cout << tot << endl;
    for (int i = 1; i <= n; i++)
        if (cut[i])
            cout << i << " ";
    return 0;
}