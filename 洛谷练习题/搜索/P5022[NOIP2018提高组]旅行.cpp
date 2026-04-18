#include <bits/stdc++.h>
using namespace std;

const int N = 500001;
int head[N], n, m, num, ans[N], tot, in[N], dis_u, dis_v, cnt, res[N], edge_num, head[N];
bool vis[N], used[N];
vector<int> e[N];

struct edge
{
    int u, v, nxt;
} te[N];

inline void add(int u, int v)
{
    te[++edge_num].nxt = head[u];
    te[edge_num].v = v;
    te[edge_num].u = u;
    head[u] = edge_num;
}

inline int read()
{
    int X = 0, w = 0;
    char ch = 0;
    while (!isdigit(ch))
    {
        w |= ch == '-', ch = getchar();
    }
    while (isdigit(ch))
        X = (X << 3) + (X << 1) + (ch ^ 48), ch = getchar();
    return w ? -X : X;
}

inline void dfs1(int x)
{
    printf("%d ", x);
    vis[x] = 1;
    for (register int i = 0; i < e[x].size(); i++)
    {
        int v = e[x][i];
        if (!vis[v])
            dfs1(v);
    }
}

inline void dfs2(int x)
{
    res[++cnt] = x;
    vis[x] = 1;
    for (register int i = 0; i < e[x].size(); i++)
    {
        int v = e[x][i];
        if ((x == dis_u && v == dis_v) || (x == dis_v && v == dis_u))
            continue;
        if (!vis[v])
            dfs2(v);
    }
}

inline void update()
{
    for (register int i = 1; i <= n; i++)
        ans[i] = res[i];
}

inline void cmp()
{
    if (!ans[1])
    {
        update();
        return;
    }
    for (register int i = 1; i <= n; i++)
        if (ans[i] > res[i])
        {
            update();
            return;
        }
        else if (ans[i] < res[i])
            return;
}

inline void topu()
{
    queue<int> q;
    for (register int i = 1; i <= n; i++)
        if (in[i] == 1)
            q.push(i), used[i] = 1;
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        used[u] = true;
        for (register int i = 0; i < e[u].size(); i++)
        {
            int v = e[u][i];
            in[v]--;
            if (in[v] == 1)
                q.push(v), used[v] = true;
        }
    }
}

int main()
{
    n = read(), m = read();
    for (register int i = 1, u, v; i <= m; i++)
    {
        u = read(), v = read();
        e[u].push_back(v);
        e[v].push_back(u);
        te[i].u = u, te[i].v = v;
        in[u]++, in[v]++;
    }
    for (register int i = 1; i <= n; i++)
        sort(e[i].begin(), e[i].end());
    if (m == n - 1)
        dfs1(1);
    else
    {
        topu();
        for (register int i = 1; i <= m; i++)
        {
            dis_u = te[i].u, dis_v = te[i].v;
            if (used[dis_u] || used[dis_v])
                continue;
            cnt = 0;
            memset(vis, 0, sizeof(vis));
            dfs2(1);
            cmp();
        }
        for (register int i = 1; i <= n; i++)
            printf("%d ", ans[i]);
    }
    return 0;
}