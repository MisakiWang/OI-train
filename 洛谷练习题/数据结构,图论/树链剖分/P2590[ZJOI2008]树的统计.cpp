#include <bits/stdc++.h>
#define int long long
#define ls (k << 1)
#define rs (k << 1 | 1)
using namespace std;

const int N = 300001;
int n, head[N], top[N], f[N], siz[N], num, cnt, dep[N], w[N], a[N], q, id[N], son[N];
string s;

struct edge
{
    int v, nxt;
} e[N << 1];

struct TREE
{
    struct tree
    {
        int sum, maxn, l, r;
    } t[N >> 4];

    void pushup(int k)
    {
        t[k].sum = t[ls].sum + t[rs].sum;
        t[k].maxn = max(t[ls].maxn, t[rs].maxn);
    }

    void build(int l, int r, int k)
    {
        t[k].l = l, t[k].r = r;
        if (l == r)
        {
            t[k].sum = t[k].maxn = w[l];
            return;
        }
        int mid = (l + r) >> 1;
        build(l, mid, ls);
        build(mid + 1, r, rs);
        pushup(k);
    }

    void update(int l, int c, int k)
    {
        if (t[k].l == l && t[k].r == l)
        {
            t[k].sum = t[k].maxn = c;
            return;
        }
        int mid = (t[k].r + t[k].l) >> 1;
        if (l <= mid)
            update(l, c, ls);
        if (l > mid)
            update(l, c, rs);
        pushup(k);
    }

    int fsum(int l, int r, int k)
    {
        int tot = 0;
        if (t[k].l >= l && t[k].r <= r)
        {
            return tot += t[k].sum;
        }
        pushup(k);
        int mid = (t[k].l + t[k].r) >> 1;
        if (l <= mid)
            tot += fsum(l, r, ls);
        if (r > mid)
            tot += fsum(l, r, rs);
        return tot;
    }

    int fmaxn(int l, int r, int k)
    {
        int maxn = -1e9;
        if (t[k].l >= l && t[k].r <= r)
        {
            return maxn = max(maxn, t[k].maxn);
        }
        pushup(k);
        int mid = (t[k].l + t[k].r) >> 1;
        if (l <= mid)
            maxn = max(maxn, fmaxn(l, r, ls));
        if (r > mid)
            maxn = max(maxn, fmaxn(l, r, rs));
        return maxn;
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
    dep[x] = deep, siz[x] = 1, f[x] = fa;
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

int query1(int x, int y)
{
    int ans = -1e9;
    while (top[x] != top[y])
    {
        if (dep[top[x]] < dep[top[y]])
            swap(x, y);
        ans = max(ans, T.fmaxn(id[top[x]], id[x], 1));
        x = f[top[x]];
    }
    if (dep[x] > dep[y])
        swap(x, y);
    ans = max(ans, T.fmaxn(id[x], id[y], 1));
    return ans;
}

int query2(int x, int y)
{
    int ans = 0;
    while (top[x] != top[y])
    {
        if (dep[top[x]] < dep[top[y]])
            swap(x, y);
        ans += T.fsum(id[top[x]], id[x], 1);
        x = f[top[x]];
    }
    if (dep[x] > dep[y])
        swap(x, y);
    ans += T.fsum(id[x], id[y], 1);
    return ans;
}

signed main()
{
    scanf("%lld", &n);
    for (int i = 1, u, v; i < n; i++)
    {
        scanf("%lld%lld", &u, &v);
        add(u, v), add(v, u);
    }
    for (int i = 1; i <= n; i++)
        scanf("%lld", &a[i]);
    scanf("%lld", &q);
    dfs1(1, 0, 1), dfs2(1, 1);
    T.build(1, n, 1);
    while (q--)
    {
        int u, v, t;
        cin >> s;
        if (s[0] == 'C')
        {
            scanf("%lld%lld", &u, &t);
            T.update(id[u], t, 1);
        }
        else if (s[0] == 'Q' && s[1] == 'M')
        {
            scanf("%lld%lld", &u, &v);
            printf("%lld\n", query1(u, v));
        }
        else
        {
            scanf("%lld%lld", &u, &v);
            printf("%lld\n", query2(u, v));
        }
    }
    return 0;
}