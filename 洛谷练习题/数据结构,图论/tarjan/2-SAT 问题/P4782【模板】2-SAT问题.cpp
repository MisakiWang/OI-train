#include <bits/stdc++.h>
using namespace std;

const int N = 2e6 + 6;
const int M = 4e6 + 6;
int tim, tot, dfn[N], low[N], belong[N], head[N], num, n, m;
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
        int k;
        tot++;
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
    for (int i = 1; i <= m; i++)
    {
        int a, b, la, lb;
        scanf("%d%d%d%d", &a, &la, &b, &lb);
        add(a + n * (la & 1), b + n * (lb ^ 1));
        add(b + n * (lb & 1), a + n * (la ^ 1));
    }
    for (int i = 1; i <= 2 * n; i++)
        if (!dfn[i])
            tarjan(i);
    for (int i = 1; i <= n; i++)
        if (belong[i] == belong[i + n])
        {
            printf("IMPOSSIBLE");
            return 0;
        }
    printf("POSSIBLE\n");
    for (int i = 1; i <= n; i++)
        printf("%d ", belong[i] < belong[i + n]);
    return 0;
}