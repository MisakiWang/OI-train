#include <bits/stdc++.h>
#define ls (k << 1)
#define rs (k << 1 | 1)
#define int long long
using namespace std;

const int N = 1e5 + 5;
int n, q, dep[N], siz[N], a[N], w[N], mp[N], id[N], num, cnt, len, top[N], f[N], son[N], head[N], c[N], root[N];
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
        int lson, rson, maxn, sum;
    } t[N << 4];

    void pushup(int rt)
    {
        t[rt].maxn = max(t[t[rt].lson].maxn, t[t[rt].rson].maxn);
        t[rt].sum = t[t[rt].lson].sum + t[t[rt].rson].sum;
    }

    void update(int &rt, int x, int l, int r, int v)
    {
        if (!rt)
            rt = ++len;
        if (l == r)
        {
            t[rt].maxn = t[rt].sum = v;
            return;
        }
        int mid = (l + r) >> 1;
        if (x <= mid)
            update(t[rt].lson, x, l, mid, v);
        else
            update(t[rt].rson, x, mid + 1, r, v);
        pushup(rt);
    }

    void del(int &rt, int x, int l, int r)
    {
        if (!rt)
            return;
        if (l == r)
        {
            t[rt].sum = t[rt].maxn = 0;
            return;
        }
        int mid = (l + r) >> 1;
        if (x <= mid)
            del(t[rt].lson, x, l, mid);
        else
            del(t[rt].rson, x, mid + 1, r);
        pushup(rt);
    }

    int findsum(int &rt, int L, int R, int l, int r)
    {

        if (!rt)
            return 0;
        if (l >= L && r <= R)
            return t[rt].sum;
        int ans = 0, mid = (l + r) >> 1;
        if (L <= mid)
            ans += findsum(t[rt].lson, L, R, l, mid);
        if (R > mid)
            ans += findsum(t[rt].rson, L, R, mid + 1, r);
        return ans;
    }

    int findmax(int &rt, int L, int R, int l, int r)
    {
        if (!rt)
            return 0;
        if (l >= L && r <= R)
            return t[rt].maxn;
        int ans = -1, mid = (l + r) >> 1;
        if (L <= mid)
            ans = max(ans, findmax(t[rt].lson, L, R, l, mid));
        if (R > mid)
            ans = max(ans, findmax(t[rt].rson, L, R, mid + 1, r));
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
    top[x] = topf, id[x] = ++cnt, w[cnt] = a[x], mp[cnt] = x;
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

int querysum(int x, int y)
{
    int ans = 0, k = c[x];
    while (top[x] != top[y])
    {
        if (dep[top[x]] < dep[top[y]])
            swap(x, y);
        ans += T.findsum(root[k], id[top[x]], id[x], 1, n);
        x = f[top[x]];
    }
    if (dep[x] > dep[y])
        swap(x, y);
    ans += T.findsum(root[k], id[x], id[y], 1, n);
    return ans;
}

int querymax(int x, int y)
{
    int ans = -1, k = c[x];
    while (top[x] != top[y])
    {
        if (dep[top[x]] < dep[top[y]])
            swap(x, y);
        ans = max(ans, T.findmax(root[k], id[top[x]], id[x], 1, n));
        x = f[top[x]];
    }
    if (dep[x] > dep[y])
        swap(x, y);
    ans = max(ans, T.findmax(root[k], id[x], id[y], 1, n));
    return ans;
}

signed main()
{
    scanf("%lld%lld", &n, &q);
    for (int i = 1; i <= n; i++)
        scanf("%lld%lld", &a[i], &c[i]);
    for (int i = 1, u, v; i < n; i++)
    {
        scanf("%lld%lld", &u, &v);
        add(u, v), add(v, u);
    }
    dfs1(1, 0, 1), dfs2(1, 1);
    for (int i = 1; i <= n; i++)
        T.update(root[c[mp[i]]], i, 1, n, w[i]);
    while (q--)
    {
        string op;
        int x, y;
        cin >> op;
        scanf("%lld%lld", &x, &y);
        if (op[1] == 'C')
        {
            T.del(root[c[x]], id[x], 1, n);
            c[x] = y;
            T.update(root[c[x]], id[x], 1, n, a[x]);
        }
        if (op[1] == 'W')
        {
            a[x] = y;
            T.update(root[c[x]], id[x], 1, n, a[x]);
        }
        if (op[1] == 'S')
            printf("%lld\n", querysum(x, y));
        if (op[1] == 'M')
            printf("%lld\n", querymax(x, y));
    }
    return 0;
}