#include <bits/stdc++.h>
using namespace std;
const int N = 1e5 + 5;
int from[N], c[N], to[N], head[N], dfn[N], low[N], in[N], belong[N], num, tot, tim, ans, n, m;
bool vis[N];
stack<int> s;
struct edge
{
    int next, v;
} e[N << 1];
void add(int u, int v)
{
    e[++num].next = head[u];
    e[num].v = v;
    head[u] = num;
}
void tarjan(int u)
{
    dfn[u] = low[u] = ++tim;
    s.push(u);
    vis[u] = 1;
    for (int i = head[u]; i; i = e[i].next)
    {
        int v = e[i].v;
        if (!dfn[v])
        {
            tarjan(v);
            low[u] = min(low[u], low[v]);
        }
        else if (vis[v])
            low[u] = min(low[u], dfn[v]);
    }
    if (dfn[u] == low[u])
    {
        tot++;
        int k;
        do
        {
            k = s.top();
            s.pop();
            in[tot]++;
            vis[k] = 0;
            belong[k] = tot;
        } while (k != u);
    }
}
int main()
{
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= m; i++)
    {
        scanf("%d%d", &from[i], &to[i]);
        add(from[i], to[i]);
    }
    for (int i = 1; i <= n; i++)
        if (!dfn[i])
            tarjan(i);
    for (int i = 1; i <= n; i++)
        for (int j = head[i]; j; j = e[j].next)
            if (belong[i] != belong[e[j].v])
                c[belong[i]]++;
    int f = 0;
    for (int i = 1; i <= tot; i++)
        if (!c[i])
        {
            if (f)
            {
                cout << 0;
                return 0;
            }
            f = i;
        }
    printf("%d", in[f]);
    return 0;
}