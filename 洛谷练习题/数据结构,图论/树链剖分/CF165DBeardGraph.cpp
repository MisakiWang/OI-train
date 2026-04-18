#include <bits/stdc++.h>
#define ls (k << 1)
#define rs (k << 1 | 1)
using namespace std;

const int N = 2e5 + 5;
int n, m, num, cnt, id[N], dep[N], top[N], f[N], siz[N], head[N], son[N];
struct edge
{
    int v, nxt, u;
} e[N << 1];

void add(int u, int v)
{
    e[++num].nxt = head[u];
    e[num].v = v;
    e[num].u = u;
    head[u] = num;
}

struct TREE
{
    struct tree
    {
        int l, r, sum;
    } t[N << 4];

    void pushup(int k)
    {
        t[k].sum = t[ls].sum + t[rs].sum;
    }

    void build(int l, int r, int k)
    {
        t[k].l = l, t[k].r = r;
        if (l == r)
            return;
        int mid = (l + r) >> 1;
        build(l, mid, ls);
        build(mid + 1, r, rs);
    }

    void update1(int o, int k)
    {
        if (t[k].l == t[k].r)
        {
            t[k].sum = 0;
            return;
        }
        int mid = (t[k].l + t[k].r) >> 1;
        if (o <= mid)
            update1(o, ls);
        if (o > mid)
            update1(o, rs);
        pushup(k);
    }

    void update2(int o, int k)
    {
        if (t[k].l == t[k].r)
        {
            t[k].sum = 1;
            return;
        }
        int mid = (t[k].l + t[k].r) >> 1;
        if (o <= mid)
            update2(o, ls);
        if (o > mid)
            update2(o, rs);
        pushup(k);
    }

    int find(int l, int r, int k)
    {
        int ans = 0;
        if (t[k].l >= l && t[k].r <= r)
            return t[k].sum;
        int mid = (t[k].l + t[k].r) >> 1;
        if (l <= mid)
            ans += find(l, r, ls);
        if (r > mid)
            ans += find(l, r, rs);
        return ans;
    }
} T;

void dfs1(int x, int fa, int deep)
{
    f[x] = fa, dep[x] = deep, siz[x] = 1;
    int mson = -1;
    for (int i = head[x]; i; i = e[i].nxt)
    {
        int v = e[i].v;
        if (v == fa)
            continue;
        dfs1(v, x, deep + 1);
        siz[x] += siz[v];
        if (siz[v] > mson)
            mson = siz[v], son[x] = v;
    }
}

void dfs2(int x, int topf)
{
    top[x] = topf, id[x] = ++cnt;
    if (!son[x])
        return;
    dfs2(son[x], topf);
    for (int i = head[x]; i; i = e[i].nxt)
    {
        int v = e[i].v;
        if (v == f[x] || v == son[x])
            continue;
        dfs2(v, v);
    }
}

int query(int x, int y)
{
    int ans = 0, g = 0;
    while (top[x] != top[y])
    {
        if (dep[top[x]] < dep[top[y]])
            swap(x, y);
        g += T.find(id[top[x]], id[x], 1);
        if (g)
            return -1;
        ans += (id[x] - id[top[x]] + 1);
        x = f[top[x]];
    }
    if (dep[x] > dep[y])
        swap(x, y);
    g += T.find(id[x] + 1, id[y], 1);
    if (g)
        return -1;
    ans += (id[y] - id[x]);
    return ans;
}

int main()
{
    scanf("%d", &n);
    for (int i = 1, u, v; i < n; i++)
    {
        scanf("%d%d", &u, &v);
        add(u, v), add(v, u);
    }
    scanf("%d", &m);
    dfs1(1, 0, 1), dfs2(1, 1);
    T.build(1, n, 1);
    while (m--)
    {
        int op, x, y;
        scanf("%d", &op);
        if (op == 1)
        {
            scanf("%d", &x);
            int u = e[x * 2].u, v = e[x * 2].v;
            if (dep[u] < dep[v])
                swap(u, v);
            T.update1(id[u], 1);
        }
        if (op == 2)
        {
            scanf("%d", &x);
            int u = e[x * 2].u, v = e[x * 2].v;
            if (dep[u] < dep[v])
                swap(u, v);
            T.update2(id[u], 1);
        }
        if (op == 3)
        {
            scanf("%d%d", &x, &y);
            printf("%d\n", query(x, y));
        }
    }
    return 0;
}