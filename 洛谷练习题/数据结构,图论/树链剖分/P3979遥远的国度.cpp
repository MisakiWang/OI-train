#include <bits/stdc++.h>
#define int long long
#define ls (k << 1)
#define rs (k << 1 | 1)
using namespace std;

const int N = 1e5 + 5;
const int K = 21;
int num, cnt, n, m, root, rt, siz[N], dep[N], son[N], f[N][50], top[N], id[N], a[N], w[N], head[N];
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
        int l, r, minn, lz;
    } t[N << 2];

    void pushup(int k)
    {
        t[k].minn = min(t[ls].minn, t[rs].minn);
    }

    void pushdown(int k)
    {
        if (t[k].lz)
        {
            t[ls].lz = t[rs].lz = t[k].lz;
            t[ls].minn = t[rs].minn = t[k].lz;
            t[k].lz = 0;
        }
    }

    void build(int l, int r, int k)
    {
        t[k].l = l, t[k].r = r;
        if (l == r)
        {
            t[k].minn = w[l];
            return;
        }
        int mid = (l + r) >> 1;
        build(l, mid, ls);
        build(mid + 1, r, rs);
        pushup(k);
    }

    void update(int l, int r, int c, int k)
    {
        if (t[k].l >= l && t[k].r <= r)
        {
            t[k].minn = t[k].lz = c;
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
        int ans = 1e18;
        if (t[k].l >= l && t[k].r <= r)
            return t[k].minn;
        pushdown(k);
        int mid = (t[k].l + t[k].r) >> 1;
        if (l <= mid)
            ans = min(ans, find(l, r, ls));
        if (r > mid)
            ans = min(ans, find(l, r, rs));
        return ans;
    }
} T;

void dfs1(int x, int fa, int deep)
{
    f[x][0] = fa, dep[x] = deep, siz[x] = 1;
    for (int i = 1; i <= K; i++)
    {
        f[x][i] = f[f[x][i - 1]][i - 1];
        if (!f[x][i])
            break;
    }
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
        if (v == f[x][0] || v == son[x])
            continue;
        dfs2(v, v);
    }
}

void change(int x, int y, int z)
{
    while (top[x] != top[y])
    {
        if (dep[top[x]] < dep[top[y]])
            swap(x, y);
        T.update(id[top[x]], id[x], z, 1);
        x = f[top[x]][0];
    }
    if (dep[x] > dep[y])
        swap(x, y);
    T.update(id[x], id[y], z, 1);
}

int getf(int x, int k)
{
    for (int i = K; i >= 0; i--)
        if (k >= (1 << i))
            x = f[x][i], k -= (1 << i);
    return x;
}

signed main()
{
    scanf("%lld%lld", &n, &m);
    for (int i = 1, u, v; i < n; i++)
    {
        scanf("%lld%lld", &u, &v);
        add(u, v), add(v, u);
    }
    for (int i = 1; i <= n; i++)
        scanf("%lld", &a[i]);
    scanf("%lld", &root);
    dfs1(root, 0, 1), dfs2(root, root);
    T.build(1, n, 1);
    while (m--)
    {
        int op, x, y, z;
        scanf("%lld", &op);
        if (op == 1)
            scanf("%lld", &rt);
        if (op == 2)
        {
            scanf("%lld%lld%lld", &x, &y, &z);
            change(x, y, z);
        }
        if (op == 3)
        {
            scanf("%lld", &x);
            if (x == rt)
            {
                printf("%lld\n", T.t[1].minn);
                continue;
            }
            y = getf(rt, dep[rt] - dep[x] - 1);
            if (dep[x] < dep[rt] && f[y][0] == x)
            {
                int a1 = T.find(1, id[y] - 1, 1), a2;
                if (id[y] + siz[y] < n)
                    a2 = T.find(id[y] + siz[y], n, 1);
                else
                    a2 = 1e18;
                printf("%lld\n", min(a1, a2));
            }
            else
                printf("%lld\n", T.find(id[x], id[x] + siz[x] - 1, 1));
        }
    }
    return 0;
}