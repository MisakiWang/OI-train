#include <bits/stdc++.h>
using namespace std;

const int N = 3e3 + 3;
const int M = 8e3 + 8;
int n, p, r, tim, tot, belong[N], dfn[N], low[N], num, head[N], ans, ru[N];
bool vis[N], used[N], in[N];
stack<int> s;
struct edge
{
    int v, nxt;
} e[M << 1];
struct jian
{
    int id, w;
} f[N];

void add(int u, int v)
{
    e[++num].nxt = head[u];
    e[num].v = v;
    head[u] = num;
}

bool cmp(jian x, jian y) { return x.w < y.w; }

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
        tot++;
        int k;
        do
        {
            k = s.top();
            s.pop();
            vis[k] = 0;
            belong[k] = tot;
        } while (k != x);
    }
}

void topu(int x)
{
    queue<int> q;
    q.push(x);
    in[x] = 1;
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        for (int i = head[u]; i; i = e[i].nxt)
        {
            int v = e[i].v;
            used[belong[v]] = 1;
            if (!in[v])
                in[v] = 1, q.push(v);
        }
    }
}

int main()
{
    scanf("%d%d", &n, &p);
    for (int i = 1; i <= p; i++)
        scanf("%d%d", &f[i].id, &f[i].w);
    scanf("%d", &r);
    sort(f + 1, f + 1 + p, cmp);
    for (int i = 1, u, v; i <= r; i++)
        scanf("%d%d", &u, &v),
            add(u, v);
    for (int i = 1; i <= n; i++)
        if (!dfn[i])
            tarjan(i);
    for (int i = 1; i <= n; i++)
        for (int j = head[i]; j; j = e[j].nxt)
        {
            int u = i, v = e[j].v;
            if (belong[u] != belong[v])
                ru[belong[v]]++;
        }
    for (int i = 1; i <= p; i++)
        if (!ru[belong[f[i].id]])
            ru[belong[f[i].id]] = 1, used[belong[f[i].id]] = 1, topu(f[i].id), ans += f[i].w;
    for (int i = 1; i <= p; i++)
        if (!used[belong[f[i].id]])
            used[belong[f[i].id]] = 1, ans += f[i].w, topu(f[i].id);

    for (int i = 1; i <= n; i++)
        if (!used[belong[i]])
        {
            printf("NO\n%d", i);
            return 0;
        }
    printf("YES\n%d", ans);
    return 0;
}