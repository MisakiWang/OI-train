#include <bits/stdc++.h>
#define int long long
#define ls (k << 1)
#define rs (k << 1 | 1)
using namespace std;

const int N = 2e5 + 5;
int n, m, num, cnt, id[N], dep[N], top[N], f[N], siz[N], head[N], son[N], fat[N], Ans[N], a[N], dis[N];
bool vis[N];
struct edge
{
    int u, v, w, nxt;
} e[N << 1];

struct bian
{
    int u, v, w, in;
} b[N << 1];

void add(int u, int v, int w)
{
    e[++num].nxt = head[u];
    e[num].v = v;
    e[num].w = w;
    e[num].u = u;
    head[u] = num;
}

struct TREE
{
    struct Tree
    {
        int l, r, maxn;
    } t[N << 2];

    void pushup(int k)
    {
        t[k].maxn = max(t[ls].maxn, t[rs].maxn);
    }

    void build(int l, int r, int k)
    {
        t[k].l = l, t[k].r = r;
        if (l == r)
        {
            t[k].maxn = dis[l];
            return;
        }
        int mid = (l + r) >> 1;
        build(l, mid, ls);
        build(mid + 1, r, rs);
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
        return ans;
    }
} T;

bool cmp(bian x, bian y) { return x.w < y.w; }

int find(int x) { return fat[x] == x ? x : fat[x] = find(fat[x]); }

void dfs1(int x, int fa, int deep)
{
    f[x] = fa, dep[x] = deep, siz[x] = 1;
    int mson = -1;
    for (int i = head[x]; i; i = e[i].nxt)
    {
        int v = e[i].v, w = e[i].w;
        if (v == fa)
            continue;
        dfs1(v, x, deep + 1);
        a[v] = w;
        siz[x] += siz[v];
        if (siz[v] > mson)
            mson = siz[v], son[x] = v;
    }
}
void dfs2(int x, int topf)
{
    top[x] = topf, id[x] = ++cnt, dis[cnt] = a[x];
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

signed main()
{
    scanf("%lld%lld", &n, &m);
    for (int i = 1; i <= m; i++)
        scanf("%lld%lld%lld", &b[i].u, &b[i].v, &b[i].w), b[i].in = i;
    for (int i = 1; i <= n; i++)
        fat[i] = i;
    sort(b + 1, b + 1 + m, cmp);
    int sum = 0, k = 0;
    for (int i = 1; i <= m; i++)
    {
        if (k == n - 1)
            break;
        int xx = find(b[i].u), yy = find(b[i].v);
        if (xx != yy)
        {
            fat[xx] = yy, k++, sum += b[i].w, vis[b[i].in] = 1;
            int u = b[i].u, v = b[i].v, w = b[i].w;
            add(u, v, w), add(v, u, w);
        }
    }
    for (int i = 1; i <= m; i++)
        if (vis[i])
            Ans[i] = sum;
    dfs1(1, 0, 1), dfs2(1, 1);
    T.build(1, n, 1);
    for (int i = 1; i <= m; i++)
    {
        if (vis[b[i].in])
            continue;
        int u = b[i].u, v = b[i].v, op = query(u, v);
        Ans[b[i].in] = sum - op + b[i].w;
        vis[b[i].in] = 1;
    }
    for (int i = 1; i <= m; i++)
        printf("%lld\n", Ans[i]);
    return 0;
}