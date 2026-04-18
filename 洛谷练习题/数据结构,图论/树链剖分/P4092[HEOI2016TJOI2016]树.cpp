#include <bits/stdc++.h>
#define ls (k << 1)
#define rs (k << 1 | 1)
using namespace std;

const int N = 1e5 + 5;
int n, q, head[N], id[N], in[N], top[N], dep[N], son[N], siz[N], f[N], num, cnt;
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
        int l, r, maxn;
    } t[N << 4];

    void pushup(int k)
    {
        t[k].maxn = max(t[ls].maxn, t[rs].maxn);
    }

    void build(int l, int r, int k)
    {
        t[k].l = l, t[k].r = r;
        t[k].maxn = -1;
        if (l == r)
            return;
        int mid = (l + r) >> 1;
        build(l, mid, ls);
        build(mid + 1, r, rs);
        pushup(k);
    }

    void update(int x, int k)
    {
        if (t[k].l == t[k].r)
        {
            t[k].maxn = x;
            return;
        }
        int mid = (t[k].l + t[k].r) >> 1;
        if (x <= mid)
            update(x, ls);
        if (x > mid)
            update(x, rs);
        pushup(k);
    }

    int find(int l, int r, int k)
    {
        int maxn = -1;
        if (t[k].l >= l && t[k].r <= r)
            return t[k].maxn;
        int mid = (t[k].l + t[k].r) >> 1;
        if (l <= mid)
            maxn = max(maxn, find(l, r, ls));
        if (r > mid)
            maxn = max(maxn, find(l, r, rs));
        pushup(k);
        return maxn;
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
    top[x] = topf, id[x] = ++cnt, in[cnt] = x;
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
    ans = max(ans, T.find(id[x], id[y], 1));
    return ans;
}

int main()
{
    scanf("%d%d", &n, &q);
    for (int i = 1, u, v; i < n; i++)
    {
        scanf("%d%d", &u, &v);
        add(u, v), add(v, u);
    }
    dfs1(1, 0, 1), dfs2(1, 1);
    T.build(1, n, 1);
    T.update(id[1], 1);
    char a;
    int x;
    while (q--)
    {
        cin >> a;
        scanf("%d", &x);
        if (a == 'Q')
            printf("%d\n", in[query(1, x)]);
        else
            T.update(id[x], 1);
    }
    return 0;
}