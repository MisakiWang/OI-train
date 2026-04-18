#include <bits/stdc++.h>
using namespace std;

const int N = 160001;
const int M = 400001;
int tim, tot, dfn[N], low[N], belong[N], head[N], num, n, m;
bool vis[N];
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
    dfn[x] = low[x] = ++tim;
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
    n <<= 1;
    for (int i = 1, a, b; i <= m; i++)
    {
        scanf("%d%d", &a, &b);
        add(a, b % 2 ? b + 1 : b - 1);
        add(b, a % 2 ? a + 1 : a - 1);
    }
    for (int i = 1; i <= n * 2; i++)
        if (!dfn[i])
            tarjan(i);
    for (int i = 1; i <= n; i += 2)
        if (belong[i] == belong[i + 1])
            return printf("NIE"), 0;
    for (int i = 1; i <= n; i += 2)
    {
        if (belong[i] < belong[i + 1])
            printf("%d\n", i);
        else
            printf("%d\n", i + 1);
    }
    return 0;
}