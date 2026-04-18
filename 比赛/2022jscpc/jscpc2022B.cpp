#include <bits/stdc++.h>
using namespace std;

const int N = 10005;
int cur[N], head[N], num = 1, n, m, s, t, dep[N], dd[N], nu, hd[N << 1];
bool vis[N], vs[N];
int prime[N], numb[N << 1], tot;

void ss(int o)
{
    for (int i = 2; i <= o; i++)
    {
        if (!numb[i])
            prime[++tot] = i;
        for (int j = 1; j <= tot && prime[j] * i <= o; j++)
        {
            numb[prime[j] * i] = prime[j];
            if (i % prime[j] == 0)
                break;
        }
    }
}

struct edge
{
    int v, nxt, w, u;
} e[5000 * 2500], ee[5000 * 2500];

void ad(int u, int v)
{
    ee[++nu].nxt = hd[u];
    ee[nu].v = v;
    ee[nu].u = u;
    hd[u] = nu;
}

void add(int u, int v, int w)
{
    e[++num].nxt = head[u];
    e[num].v = v;
    e[num].w = w;
    e[num].u = u;
    head[u] = num;
}

bool bfs()
{
    for (int i = 0; i <= n + 1; i++)
        cur[i] = head[i], vis[i] = 0, dep[i] = 0;
    queue<int> q;
    q.push(s);
    dep[s] = 1;
    vis[s] = 1;
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        for (int i = head[u]; i; i = e[i].nxt)
        {
            int v = e[i].v, w = e[i].w;
            if (w && !dep[v])
            {
                dep[v] = dep[u] + 1;
                if (!vis[v])
                    vis[v] = 1, q.push(v);
            }
        }
    }
    return dep[t];
}

int dfs(int u, int in)
{
    if (u == t)
        return in;
    int out = 0, res;
    for (int i = cur[u]; i && in; i = e[i].nxt)
    {
        cur[u] = i;
        int v = e[i].v, w = e[i].w;
        if (w && dep[v] == dep[u] + 1)
        {
            res = dfs(v, min(w, in));
            e[i].w -= res, e[i ^ 1].w += res;
            in -= res, out += res;
        }
    }
    if (out == 0)
        dep[u] = 0;
    return out;
}

int ans[N / 3][N], op;
int ct[N / 3];
void dfs1(int u, int fa)
{
    vs[u] = 1;
    ans[op][++ct[op]] = u;
    for (int i = hd[u]; i; i = ee[i].nxt)
    {
        int u = ee[i].u, v = ee[i].v;
        if (v == fa || vs[v])
            continue;
        dfs1(v, u);
    }
}

int main()
{
    ss((N << 1) - 3);
    scanf("%d", &n);
    s = 0, t = n + 1;
    for (int i = 1; i <= n; i++)
    {
        if (i % 2)
            add(s, i, 2), add(i, s, 0);
        else
            add(i, t, 2), add(t, i, 0);
    }
    for (int i = 1; i <= n - 1; i += 2)
        for (int j = 2; j <= n; j += 2)
            if (!numb[i + j])
                add(i, j, 1), add(j, i, 0);
    while (bfs())
        dfs(s, 1e18);
    for (int i = 2; i <= num; i += 2)
    {
        if (e[i].u == s || e[i].u == t || e[i].v == s || e[i].v == t)
            continue;
        int v = e[i].v, u = e[i].u;
        if (e[i].w == 0)
        {
            dd[v]++, dd[u]++;
            ad(u, v), ad(v, u);
        }
    }
    for (int i = 1; i <= n; i++)
        if (dd[i] == 0)
        {
            printf("-1");
            return 0;
        }
    for (int i = 1; i <= n; i++)
    {
        if (vs[i])
            continue;
        op++;
        dfs1(i, 0);
        if (ct[op] < 3)
        {
            printf("-1");
            return 0;
        }
    }
    printf("%d\n", op);
    for (int i = 1; i <= op; i++)
    {
        printf("%d ", ct[i]);
        for (int j = 1; j <= ct[i]; j++)
        {
            if (j != ct[i])
                printf("%d ", ans[i][j]);
            else
                printf("%d", ans[i][j]);
        }
        printf("\n");
    }
    return 0;
}