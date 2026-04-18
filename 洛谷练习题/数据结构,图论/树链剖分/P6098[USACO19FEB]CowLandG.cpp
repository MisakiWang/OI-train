#include <bits/stdc++.h>
#define ls (k << 1)
#define rs (k << 1 | 1)
using namespace std;

const int N = 1e5 + 5;
int n, q, a[N], w[N], id[N], top[N], siz[N], son[N], f[N], head[N], num, cnt, dep[N];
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
        int l, r, sum;
    } t[N << 4];

    void pushup(int k)
    {
        t[k].sum = t[ls].sum ^ t[rs].sum;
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

    void update(int x, int k, int c)
    {
        if (t[k].l == t[k].r)
        {
            t[k].sum = c;
            return;
        }
        int mid = (t[k].l + t[k].r) >> 1;
        if (x <= mid)
            update(x, ls, c);
        else
            update(x, rs, c);
        pushup(k);
    }

    int find(int l, int r, int k)
    {
        int ans = 0;
        if (t[k].l >= l && t[k].r <= r)
            return t[k].sum;
        int mid = (t[k].l + t[k].r) >> 1;
        if (l <= mid)
            ans = ans ^ find(l, r, ls);
        if (r > mid)
            ans = ans ^ find(l, r, rs);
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
    int ans = 0;
    while (top[x] != top[y])
    {
        if (dep[top[x]] < dep[top[y]])
            swap(x, y);
        ans = ans ^ T.find(id[top[x]], id[x], 1);
        x = f[top[x]];
    }
    if (dep[x] > dep[y])
        swap(x, y);
    ans = ans ^ T.find(id[x], id[y], 1);
    return ans;
}

int main()
{
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; i++)
        scanf("%d", &a[i]);
    for (int i = 1, u, v; i < n; i++)
    {
        scanf("%d%d", &u, &v);
        add(u, v), add(v, u);
    }
    dfs1(1, 0, 1), dfs2(1, 1);
    T.build(1, n, 1);
    while (q--)
    {
        int x, y, z;
        scanf("%d%d%d", &x, &y, &z);
        if (x == 1)
            T.update(id[y], 1, z);
        else
            printf("%d\n", query(y, z));
    }
    return 0;
}