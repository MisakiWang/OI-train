const int N = 2e5 + 5;
int head[N], dfn[N], low[N], num, cnt, tot;
bool cut[N];

void tarjan(int u, int fa)
{
    dfn[u] = low[u] = ++cnt;
    int c = 0;
    for (int i = head[u]; i; i = e[i].next)
    {
        int v = e[i].v;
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