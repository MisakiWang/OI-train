#include <bits/stdc++.h>
#define ls (k << 1)
#define rs (k << 1 | 1)
using namespace std;

const int N = 5e5 + 5;
int dep[N], son[N], siz[N], id[N], f[N], top[N], n, m, num, cnt, head[N];
struct edge
{
    int v, nxt;
} e[N << 1];

void add(int u, int v)
{
    e[++num].nxt = head[u];
    e[num].v = v;
    head[u] = num;
}

struct TREE
{
    struct Tree
    {
        int l, r, tag, sum;
    } t[N << 4];

    void build(int l, int r, int k)
    {
        t[k].l = l, t[k].r = r, t[k].tag = -1;
        if (l == r)
            return;
        int mid = (l + r) >> 1;
        build(l, mid, ls);
        build(mid + 1, r, rs);
    }

    void pushdown(int k)
    {
        if (t[k].tag != -1)
        {
            t[ls].tag = t[k].tag, t[rs].tag = t[k].tag;
            if (t[ls].l == t[ls].r)
                t[ls].sum = t[ls].tag, t[ls].tag = -1;
            if (t[rs].l == t[rs].r)
                t[rs].sum = t[rs].tag, t[rs].tag = -1;
            t[k].tag = -1;
        }
    }

    void update1(int l, int r, int k)
    {
        if (t[k].l >= l && t[k].r <= r)
        {
            t[k].sum = t[k].tag = 1;
            return;
        }
        int mid = (t[k].l + t[k].r) >> 1;
        pushdown(k);
        if (l <= mid)
            update1(l, r, ls);
        if (r > mid)
            update1(l, r, rs);
    }

    void update2(int l, int r, int k)
    {
        if (t[k].l >= l && t[k].r <= r)
        {
            t[k].sum = t[k].tag = 0;
            return;
        }
        int mid = (t[k].l + t[k].r) >> 1;
        pushdown(k);
        if (l <= mid)
            update2(l, r, ls);
        if (r > mid)
            update2(l, r, rs);
    }

    int find(int o, int k)
    {
        int ans;
        if (t[k].l == t[k].r)
            return t[k].sum;
        int mid = (t[k].l + t[k].r) >> 1;
        pushdown(k);
        if (o <= mid)
            ans = find(o, ls);
        if (o > mid)
            ans = find(o, rs);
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

void change(int x, int y)
{
    while (top[x] != top[y])
    {
        if (dep[top[x]] < dep[top[y]])
            swap(x, y);
        T.update2(id[top[x]], id[x], 1);
        x = f[top[x]];
    }
    if (dep[x] > dep[y])
        swap(x, y);
    T.update2(id[x], id[y], 1);
}

int main()
{
    scanf("%d", &n);
    for (int i = 1, u, v; i < n; i++)
    {
        scanf("%d%d", &u, &v);
        add(u, v), add(v, u);
    }
    dfs1(1, 0, 1), dfs2(1, 1);
    T.build(1, n, 1);
    scanf("%d", &m);
    while (m--)
    {
        int op, x;
        scanf("%d%d", &op, &x);
        if (op == 1)
            T.update1(id[x], id[x] + siz[x] - 1, 1);
        if (op == 2)
            change(1, x);
        if (op == 3)
            printf("%d\n", T.find(id[x], 1));
    }
    return 0;
}