#include <bits/stdc++.h>
using namespace std;

int n, x, num, top, col, in[10001], out[10001], dfn[10001], low[10001], belong[10001], sumin, sumout, tot, sz, st[10001];
int head[10001], dis[10001], vis[10001], fr[10001];
struct bian
{
    int v, next;
} e[10001];

void add(int u, int v)
{
    e[++num].next = head[u];
    e[num].v = v;
    fr[num] = u;
    head[u] = num;
}

void tarjan(int x)
{
    dfn[x] = low[x] = ++tot;
    st[++top] = x;
    for (int i = head[x]; i; i = e[i].next)
    {
        int v = e[i].v;
        if (!dfn[v])
        {
            tarjan(v);
            low[x] = min(low[x], low[v]);
        }
        else if (!belong[v])
            low[x] = min(low[x], dfn[v]);
    }
    if (low[x] == dfn[x])
    {
        belong[x] = ++col;
        while (st[top] != x)
        {
            belong[st[top]] = col;
            top--;
        }
        top--;
    }
}

int main()
{
    scanf("%d", &n);
    for (int i = 1; i <= n; i++)
    {
        scanf("%d", &x);
        while (x != 0)
        {
            add(i, x);
            scanf("%d", &x);
        }
    }
    for (int i = 1; i <= n; i++)
        if (!dfn[i])
            tarjan(i);
    for (int i = n; i >= 1; i--)
        for (int j = head[i]; j; j = e[j].next)
        {
            int v = e[j].v;
            if (belong[i] != belong[v])
            {
                out[belong[i]]++;
                in[belong[v]]++;
            }
        }
    for (int i = 1; i <= col; i++)
    {
        sumin += (in[i] == 0 ? 1 : 0);
        sumout += (out[i] == 0 ? 1 : 0);
    }
    if (col == 1)
    {
        printf("1\n0");
        return 0;
    }
    printf("%d\n%d", sumin, max(sumin, sumout));
    return 0;
}