#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 5;
int n, m, num, tim, dfn[N], hd[N], low[N], scc[N], sum, head[N], belong[N], dis[N], T, tot, ans, r[N];
bool vis[N];
stack<int> s;
struct edge
{
    int v, nxt, u;
} e[N << 1], te[N << 1];

void add(int u, int v)
{
    e[++num].nxt = head[u];
    e[num].v = v;
    e[num].u = u;
    head[u] = num;
}

void add1(int u, int v)
{
    te[++sum].nxt = hd[u];
    te[sum].v = v;
    hd[u] = sum;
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
        tot++;
        int k;
        do
        {
            k = s.top();
            s.pop();
            vis[k] = 0;
            belong[k] = tot;
            dis[tot]++;
        } while (k != x);
    }
}

void topu()
{
    queue<int> q;
    for (int i = 1; i <= tot; i++)
        if (!r[i])
            q.push(i), scc[i] = dis[i];
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        for (int i = hd[u]; i; i = te[i].nxt)
        {
            int v = te[i].v;
            scc[v] = max(scc[v], scc[u] + dis[v]);
            r[v]--;
            if (!r[v])
                q.push(v);
        }
    }
}

int main()
{
    scanf("%d", &T);
    while (T--)
    {
        ans = num = tim = sum = tot = 0;
        for (int i = 0; i <= N; i++)
            scc[i] = r[i] = dfn[i] = low[i] = head[i] = hd[i] = belong[i] = dis[i] = 0, vis[i] = 0;
        memset(e, 0, sizeof(e));
        memset(te, 0, sizeof(te));
        scanf("%d%d", &n, &m);
        for (int i = 1, u, v; i <= m; i++)
        {
            scanf("%d%d", &u, &v);
            add(u, v);
        }
        for (int i = 1; i <= n; i++)
            if (!dfn[i])
                tarjan(i);
        for (int i = 1; i <= num; i++)
        {
            int u = e[i].u, v = e[i].v;
            if (belong[u] != belong[v])
                add1(belong[u], belong[v]), r[belong[v]]++;
        }
        topu();
        for (int i = 1; i <= tot; i++)
            ans = max(ans, scc[i]);
        printf("%d\n", ans);
    }
    return 0;
}