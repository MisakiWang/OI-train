#include <bits/stdc++.h>
#define int long long
#define ls (k << 1)
#define rs (k << 1 | 1)
using namespace std;

const int N = 1e5 + 5;
int n, head[N], num, cnt, siz[N], dep[N], top[N], son[N], f[N], id[N], w[N], a[N], g;
struct edge
{
    int nxt, v, w;
} e[N << 1];
struct bian
{
    int u, v, w;
} te[N << 1];

void add(int u, int v, int w)
{
    e[++num].nxt = head[u];
    e[num].v = v;
    e[num].w = w;
    head[u] = num;
}

struct TREE
{
    struct Tree
    {
        int l, r, maxn;
    } t[N << 4];

    void pushup(int k)
    {
        t[k].maxn = max(t[ls].maxn, t[rs].maxn);
    }

    void build(int l, int r, int k)
    {
        t[k].l = l, t[k].r = r;
        if (l == r)
        {
            t[k].maxn = w[l];
            return;
        }
        int mid = (l + r) >> 1;
        build(l, mid, ls);
        build(mid + 1, r, rs);
        pushup(k);
    }

    void update(int o, int x, int k)
    {
        if (t[k].l == o && t[k].r == o)
        {
            t[k].maxn = x;
            return;
        }
        int mid = (t[k].l + t[k].r) >> 1;
        if (o <= mid)
            update(o, x, ls);
        if (o > mid)
            update(o, x, rs);
        pushup(k);
    }

    int find(int l, int r, int k)
    {
        int ans = -1;
        if (t[k].l >= l && t[k].r <= r)
            return t[k].maxn;
        int mid = (t[k].l + t[k].r) >> 1;
        if (l <= mid)
            ans = max(ans, find(l, r, ls));
        if (r > mid)
            ans = max(ans, find(l, r, rs));
        pushup(k);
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
    ans = max(ans, T.find(id[x] + 1, id[y], 1));
    return ans;
}

void init()
{
    memset(head, 0, sizeof(head));
    memset(e, 0, sizeof(e));
    memset(T.t, 0, sizeof(T.t));
    memset(siz, 0, sizeof(siz));
    memset(f, 0, sizeof(f));
    memset(son, 0, sizeof(son));
    memset(dep, 0, sizeof(dep));
    memset(top, 0, sizeof(top));
    memset(id, 0, sizeof(id));
    memset(w, 0, sizeof(w));
    memset(a, 0, sizeof(a));
    memset(te, 0, sizeof(te));
    num = cnt = 0;
}

signed main()
{
    scanf("%lld", &g);
    while (g--)
    {
        init();
        scanf("%lld", &n);
        for (int i = 1, u, v, w; i < n; i++)
        {
            scanf("%lld%lld%lld", &u, &v, &w);
            add(u, v, w), add(v, u, w);
            te[i].u = u, te[i].v = v, te[i].w = w;
        }
        dfs1(1, 0, 1);
        for (int i = 1; i < n; i++)
        {
            int u = te[i].u, v = te[i].v, w = te[i].w;
            if (dep[u] < dep[v])
                swap(u, v);
            a[u] = w;
        }
        dfs2(1, 1);
        T.build(1, n, 1);
        while (1)
        {
            string s;
            int x, y;
            cin >> s;
            if (s[0] == 'D')
                break;
            scanf("%lld%lld", &x, &y);
            if (s[0] == 'C')
            {
                int u = te[x].u, v = te[x].v;
                if (dep[u] < dep[v])
                    swap(u, v);
                T.update(id[u], y, 1);
            }
            else
            {
                if (x == y)
                    printf("0\n");
                else
                    printf("%lld\n", query(x, y));
                puts("");
            }
        }
    }
    return 0;
}