#include <bits/stdc++.h>
using namespace std;

const int N = 501;
const int M = 5001;
int tim, tot, n, m, t, dfn[N], low[N], belong[N], head[N], num;
stack<int> s;
bool vis[N];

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
    dfn[x] = low[x] = ++tim;
    vis[x] = 1;
    s.push(x);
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
    scanf("%d", &t);
    while (t--)
    {
        memset(head, 0, sizeof(head));
        num = 0, tot = 0, tim = 0;
        memset(e, 0, sizeof(e));
        memset(dfn, 0, sizeof(dfn));
        memset(belong, 0, sizeof(belong));
        memset(dfn, 0, sizeof(dfn));
        memset(low, 0, sizeof(low));
        memset(vis, 0, sizeof(vis));
        bool f = 0;
        scanf("%d%d", &n, &m);
        for (int i = 1; i <= m; i++)
        {
            char op;
            int a, b;
            cin >> op;
            if (op == 'm')
            {
                scanf("%d", &a);
                cin >> op;
                scanf("%d", &b);
                if (op == 'm')
                    add(a + n, b), add(b + n, a);
                else
                    add(a + n, b + n), add(b, a);
            }
            else
            {
                scanf("%d", &a);
                cin >> op;
                scanf("%d", &b);
                if (op == 'm')
                    add(a, b), add(b + n, a + n);
                else
                    add(a, b + n), add(b, a + n);
            }
        }
        for (int i = 1; i <= n * 2; i++)
            if (!dfn[i])
                tarjan(i);
        for (int i = 1; i <= n; i++)
            if (belong[i] == belong[i + n])
            {
                f = 1;
                break;
            }
        if (f)
        {
            printf("BAD\n");
            continue;
        }
        printf("GOOD\n");
    }
    return 0;
}