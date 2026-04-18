#include <bits/stdc++.h>
#define int long long
#define ls (k << 1)
#define rs (k << 1 | 1)
using namespace std;

const int N = 100001;
int n, m, a[N], w[N], id[N], f[N], top[N], son[N], siz[N], num, cnt, ans, head[N], dep[N];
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

    void pushdown(int k)
    {
        t[ls].lz += t[k].lz, t[rs].lz += t[k].lz;
        t[ls].sum += t[k].lz * (t[ls].r - t[ls].l + 1);
        t[rs].sum += t[k].lz * (t[rs].r - t[rs].l + 1);
        t[k].lz = 0;
    }

    void update(int l, int r, int c, int k)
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
            tot += t[k].sum;
            return tot;
        }
        pushdown(k);
        int mid = (t[k].l + t[k].r) >> 1;
        if (l <= mid)
            tot += find(l, r, ls);
        if (r > mid)
            tot += find(l, r, rs);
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
    id[x] = ++cnt, w[cnt] = a[x], top[x] = topf;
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

int query(int x)
{
    int ans = 0, y = 1;
    while (top[x] != top[y])
    {
        if (dep[top[x]] < dep[top[y]])
            swap(x, y);
        ans += T.find(id[top[x]], id[x], 1);
        x = f[top[x]];
    }
    if (dep[x] > dep[y])
        swap(x, y);
    ans += T.find(id[x], id[y], 1);
    return ans;
}

signed main()
{
    scanf("%lld%lld", &n, &m);
    for (int i = 1; i <= n; i++)
        scanf("%lld", &a[i]);
    for (int i = 1, u, v; i < n; i++)
    {
        scanf("%lld%lld", &u, &v);
        add(u, v), add(v, u);
    }
    dfs1(1, 0, 1), dfs2(1, 1);
    T.build(1, n, 1);
    while (m--)
    {
        int op, x, a;
        scanf("%lld", &op);
        if (op == 1)
        {
            scanf("%lld%lld", &x, &a);
            T.update(id[x], id[x], a, 1);
        }
        if (op == 2)
        {
            scanf("%lld%lld", &x, &a);
            T.update(id[x], id[x] + siz[x] - 1, a, 1);
        }
        if (op == 3)
        {
            scanf("%lld", &x);
            printf("%lld\n", query(x));
        }
    }
    return 0;
}