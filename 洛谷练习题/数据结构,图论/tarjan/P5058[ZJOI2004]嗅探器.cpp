#include <bits/stdc++.h>
using namespace std;

const int N = 200001;
const int M = 500001;
int head[N], dfn[N], low[N], num, tim, n, a, b;
bool cut[N];
struct edge
{
    int nxt, v;
} e[M << 1];

void add(int u, int v)
{
    e[++num].nxt = head[u];
    e[num].v = v;
    head[u] = num;
}

void tarjan(int x)
{
    dfn[x] = low[x] = ++tim;
    for (int i = head[x]; i; i = e[i].nxt)
    {
        int v = e[i].v;
        if (!dfn[v])
        {
            tarjan(v);
            low[x] = min(low[x], low[v]);
            if (low[v] >= dfn[x] && x != a && dfn[b] >= dfn[v])
                cut[x] = 1;
        }
        low[x] = min(low[x], dfn[v]);
    }
}

int main()
{
    scanf("%d", &n);
    int u, v;
    while (1)
    {
        scanf("%d%d", &u, &v);
        if (u == 0 && v == 0)
            break;
        add(u, v), add(v, u);
    }
    scanf("%d%d", &a, &b);
    tarjan(a);
    for (int i = 1; i <= n; i++)
        if (cut[i])
        {
            printf("%d", i);
            return 0;
        }
    printf("No solution");
    return 0;
}