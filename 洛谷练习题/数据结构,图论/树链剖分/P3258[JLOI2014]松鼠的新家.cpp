#include <bits/stdc++.h>
#define ls (k << 1)
#define rs (k << 1 | 1)
#define int long long
using namespace std;

const int N = 300001;
int n, head[N], dep[N], siz[N], son[N], num, cnt, f[N], id[N], w[N], a[N], top[N];
struct edge
{
    int v, nxt;
} e[N << 1];

struct TREE
{
    struct Tree
    {
        int l, r, sum, lz;
    } t[N << 4];

    void pushup(int k)
    {
        t[k].sum = t[ls].sum + t[rs].sum;
    }

    void pushdown(int k)
    {
        t[ls].lz += t[k].lz, t[rs].lz += t[k].lz;
        t[ls].sum += t[k].lz * (t[ls].r - t[ls].l + 1);
        t[rs].sum += t[k].lz * (t[rs].r - t[rs].l + 1);
        t[k].lz = 0;
    }

    void build(int l, int r, int k)
    {
        t[k].l = l, t[k].r = r;
        if (l == r)
        {
            t[k].sum = w[l];
            return;
        }
        int mid = (l + r) >> 1;
        build(l, mid, ls);
        build(mid + 1, r, rs);
        pushup(k);
    }

    void update(int l, int r, int k, int c)
    {
        if (t[k].l >= l && t[k].r <= r)
        {
            t[k].lz += c;
            t[k].sum += c * (t[k].r - t[k].l + 1);
            return;
        }
        pushdown(k);
        int mid = (t[k].l + t[k].r) >> 1;
        if (l <= mid)
            update(l, r, ls, c);
        if (r > mid)
            update(l, r, rs, c);
        pushup(k);
    }

    int find(int p, int k)
    {
        int ans = 0;
        if (t[k].l == p && t[k].r == p)
            return t[k].sum;
        int mid = (t[k].l + t[k].r) >> 1;
        pushdown(k);
        if (p <= mid)
            ans += find(p, ls);
        if (p > mid)
            ans += find(p, rs);
        pushup(k);
        return ans;
    }
} T;

void add(int u, int v)
{
    e[++num].nxt = head[u];
    e[num].v = v;
    head[u] = num;
}

void dfs1(int x, int fa, int deep)
{
    f[x] = fa, siz[x] = 1, dep[x] = deep;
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
    id[x] = ++cnt, top[x] = topf;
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

void change(int x, int y, int w)
{
    while (top[x] != top[y])
    {
        if (dep[top[x]] < dep[top[y]])
            swap(x, y);
        T.update(id[top[x]], id[x], 1, w);
        x = f[top[x]];
    }
    if (dep[x] > dep[y])
        swap(x, y);
    T.update(id[x], id[y], 1, w);
}

signed main()
{
    scanf("%lld", &n);
    for (int i = 1; i <= n; i++)
        scanf("%lld", &a[i]);
    for (int i = 1, u, v; i < n; i++)
    {
        scanf("%lld%lld", &u, &v);
        add(u, v), add(v, u);
    }
    T.build(1, n, 1);
    dfs1(1, 0, 1), dfs2(1, 1);
    for (int i = 1; i < n; i++)
    {
        int x = a[i], y = a[i + 1];
        change(x, y, 1);
        change(y, y, -1);
    }
    for (int i = 1; i <= n; i++)
        printf("%lld\n", T.find(id[i], 1));
    return 0;
}