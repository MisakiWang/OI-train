#include <bits/stdc++.h>
#define int long long
#define ls (k << 1)
#define rs (k << 1 | 1)
using namespace std;

const int N = 1e5 + 5;
int a[N], w[N], id[N], top[N], siz[N], son[N], dep[N], f[N], head[N], n, num, cnt;
struct edge
{
    int v, nxt, u, w;
} e[N << 1];

void add(int u, int v, int w)
{
    e[++num].nxt = head[u];
    e[num].w = w;
    e[num].v = v;
    e[num].u = u;
    head[u] = num;
}

struct TREE
{
    struct Tree
    {
        int l, r, maxn, lz, tag;
    } t[N << 4];

    void pushup(int k)
    {
        t[k].maxn = max(t[ls].maxn, t[rs].maxn);
    }

    void pushdown(int k)
    {
        if (t[k].tag)
        {
            t[ls].tag = t[rs].tag = t[k].tag;
            t[ls].maxn = t[rs].maxn = t[k].tag;
            t[k].tag = t[ls].lz = t[rs].lz = 0;
        }
        if (t[k].lz)
        {
            t[ls].lz += t[k].lz, t[rs].lz += t[k].lz;
            t[ls].maxn += t[k].lz, t[rs].maxn += t[k].lz;
            t[k].lz = 0;
        }
    }

    void build(int l, int r, int k)
    {
        t[k].l = l, t[k].r = r;
        if (t[k].l == t[k].r)
        {
            t[k].maxn = w[l];
            return;
        }
        int mid = (l + r) >> 1;
        build(l, mid, ls);
        build(mid + 1, r, rs);
        pushup(k);
    }

    void update1(int o, int w, int k)
    {
        if (t[k].l == t[k].r)
        {
            t[k].maxn = w;
            t[k].lz = 0;
            t[k].tag = w;
            return;
        }
        pushdown(k);
        int mid = (t[k].l + t[k].r) >> 1;
        if (o <= mid)
            update1(o, w, ls);
        if (o > mid)
            update1(o, w, rs);
        pushup(k);
    }

    void update2(int l, int r, int w, int k)
    {
        if (t[k].l >= l && t[k].r <= r)
        {
            t[k].maxn = w;
            t[k].lz = 0;
            t[k].tag = w;
            return;
        }
        pushdown(k);
        int mid = (t[k].l + t[k].r) >> 1;
        if (l <= mid)
            update2(l, r, w, ls);
        if (r > mid)
            update2(l, r, w, rs);
        pushup(k);
    }

    void update3(int l, int r, int w, int k)
    {
        if (t[k].l >= l && t[k].r <= r)
        {
            t[k].maxn += w;
            t[k].lz += w;
            return;
        }
        pushdown(k);
        int mid = (t[k].l + t[k].r) >> 1;
        if (l <= mid)
            update3(l, r, w, ls);
        if (r > mid)
            update3(l, r, w, rs);
        pushup(k);
    }

    int find(int l, int r, int k)
    {
        int ans = -1;
        if (t[k].l >= l && t[k].r <= r)
            return t[k].maxn;
        int mid = (t[k].l + t[k].r) >> 1;
        pushdown(k);
        if (l <= mid)
            ans = max(ans, find(l, r, ls));
        if (r > mid)
            ans = max(ans, find(l, r, rs));
        return ans;
    }
} T;

void dfs1(int x, int fa, int deep)
{
    dep[x] = deep, f[x] = fa, siz[x] = 1;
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
    top[x] = topf, id[x] = ++cnt, w[cnt] = a[x];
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

void change1(int x, int y, int z)
{
    while (top[x] != top[y])
    {
        if (dep[top[x]] < dep[top[y]])
            swap(x, y);
        T.update2(id[top[x]], id[x], z, 1);
        x = f[top[x]];
    }
    if (dep[x] > dep[y])
        swap(x, y);
    if (x != y)
        T.update2(id[x] + 1, id[y], z, 1);
}

void change2(int x, int y, int z)
{
    while (top[x] != top[y])
    {
        if (dep[top[x]] < dep[top[y]])
            swap(x, y);
        T.update3(id[top[x]], id[x], z, 1);
        x = f[top[x]];
    }
    if (dep[x] > dep[y])
        swap(x, y);
    if (x != y)
        T.update3(id[x] + 1, id[y], z, 1);
}

int query(int x, int y)
{
    int ans = -1;
    while (top[x] != top[y])
    {
        if (dep[top[x]] < dep[top[y]])
            swap(x, y);
        ans = max(ans, T.find(id[top[x]], id[x], 1));
        x = f[top[x]];
    }
    if (dep[x] > dep[y])
        swap(x, y);
    if (x != y)
        ans = max(ans, T.find(id[x] + 1, id[y], 1));
    return ans;
}

signed main()
{
    scanf("%lld", &n);
    for (int i = 1, u, v, w; i < n; i++)
    {
        scanf("%lld%lld%lld", &u, &v, &w);
        add(u, v, w), add(v, u, w);
    }
    dfs1(1, 0, 1);
    for (int i = 1; i <= num; i += 2)
    {
        int u = e[i].u, v = e[i].v, w = e[i].w;
        if (dep[u] < dep[v])
            swap(u, v);
        a[u] = w;
    }
    dfs2(1, 1);
    T.build(1, n, 1);
    while (1)
    {
        string s;
        int x, y, z;
        cin >> s;
        if (s[0] == 'S')
            break;
        if (s[1] == 'h')
        {
            scanf("%lld%lld", &x, &y);
            x *= 2;
            int u = e[x].u, v = e[x].v;
            if (dep[u] < dep[v])
                swap(u, v);
            T.update1(id[u], y, 1);
        }
        if (s[1] == 'o')
        {
            scanf("%lld%lld%lld", &x, &y, &z);
            change1(x, y, z);
        }
        if (s[1] == 'd')
        {
            scanf("%lld%lld%lld", &x, &y, &z);
            change2(x, y, z);
        }
        if (s[1] == 'a')
        {
            scanf("%lld%lld", &x, &y);
            printf("%lld\n", query(x, y));
        }
    }
    return 0;
}