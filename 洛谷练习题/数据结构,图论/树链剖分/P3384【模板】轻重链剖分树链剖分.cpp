#include <bits/stdc++.h>
#define ls (k << 1)
#define rs (k << 1 | 1)
using namespace std;

const int N = 1e5 + 5;
int n, m, r, p, a[N], f[N], id[N], son[N], siz[N], num, cnt, head[N], w[N], dep[N], top[N];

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
        t[k].sum = (t[ls].sum + t[rs].sum) % p;
    }

    void build(int l, int r, int k)
    {
        t[k].l = l, t[k].r = r;
        if (l == r)
        {
            t[k].sum = w[l] % p;
            return;
        }
        int mid = (l + r) >> 1;
        build(l, mid, ls);
        build(mid + 1, r, rs);
        pushup(k);
    }

    void pushdown(int k)
    {
        t[ls].lz += t[k].lz, t[rs].lz += t[k].lz;
        t[ls].sum = (t[ls].sum + t[k].lz * (t[ls].r - t[ls].l + 1)) % p;
        t[rs].sum = (t[rs].sum + t[k].lz * (t[rs].r - t[rs].l + 1)) % p;
        t[k].lz = 0;
    }

    void update(int l, int r, int c, int k)
    {
        if (t[k].l >= l && t[k].r <= r)
        {
            t[k].lz += c;
            t[k].sum = (t[k].sum + c * (t[k].r - t[k].l + 1)) % p;
            return;
        }
        pushdown(k);
        int mid = (t[k].l + t[k].r) >> 1;
        if (l <= mid)
            update(l, r, c, ls);
        if (r > mid)
            update(l, r, c, rs);
        pushup(k);
    }

    int find(int l, int r, int k)
    {
        int tot = 0;
        if (t[k].l >= l && t[k].r <= r)
        {
            tot = (tot + t[k].sum) % p;
            return tot;
        }
        pushdown(k);
        int mid = (t[k].l + t[k].r) >> 1;
        if (l <= mid)
            tot = (tot + find(l, r, ls)) % p;
        if (r > mid)
            tot = (tot + find(l, r, rs)) % p;
        return tot;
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
    dep[x] = deep;
    f[x] = fa;
    siz[x] = 1;
    int mson = -1;
    for (int i = head[x]; i; i = e[i].nxt)
    {
        int v = e[i].v;
        if (v == fa)
            continue;
        dfs1(v, x, deep + 1);
        siz[x] += siz[v];
        if (siz[v] > mson)
            son[x] = v, mson = siz[v];
    }
}

void dfs2(int x, int topf)
{
    id[x] = ++cnt;
    w[cnt] = a[x];
    top[x] = topf;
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

void change1(int x, int y, int k)
{
    while (top[x] != top[y])
    {
        if (dep[top[x]] < dep[top[y]])
            swap(x, y);
        T.update(id[top[x]], id[x], k % p, 1);
        x = f[top[x]];
    }
    if (dep[x] > dep[y])
        swap(x, y);
    T.update(id[x], id[y], k % p, 1);
}

int query1(int x, int y)
{
    int ans = 0;
    while (top[x] != top[y])
    {
        if (dep[top[x]] < dep[top[y]])
            swap(x, y);
        ans = (ans + T.find(id[top[x]], id[x], 1)) % p;
        x = f[top[x]];
    }
    if (dep[x] > dep[y])
        swap(x, y);
    ans = (ans + T.find(id[x], id[y], 1)) % p;
    return ans;
}

int main()
{
    scanf("%d%d%d%d", &n, &m, &r, &p);
    for (int i = 1; i <= n; i++)
        scanf("%d", &a[i]);
    for (int i = 1, u, v; i < n; i++)
    {
        scanf("%d%d", &u, &v);
        add(u, v), add(v, u);
    }
    dfs1(r, 0, 1);
    dfs2(r, r);
    T.build(1, n, 1);
    while (m--)
    {
        int op, x, y, z;
        scanf("%d", &op);
        if (op == 1)
        {
            scanf("%d%d%d", &x, &y, &z);
            change1(x, y, z % p);
        }
        if (op == 2)
        {
            scanf("%d%d", &x, &y);
            printf("%d\n", query1(x, y));
        }
        if (op == 3)
        {
            scanf("%d%d", &x, &z);
            T.update(id[x], id[x] + siz[x] - 1, z % p, 1);
        }
        if (op == 4)
        {
            scanf("%d", &x);
            printf("%d\n", T.find(id[x], id[x] + siz[x] - 1, 1));
        }
    }
    return 0;
}