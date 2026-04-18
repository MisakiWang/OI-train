#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 3e5 + 5;
const int mod = 998244353;
int head[N], n, m, num, dep[N], top[N], son[N], f[N], siz[N], s[N][60], ans;
struct edge
{
    int v, nxt;
} e[N << 1];

inline int power(int a, int t)
{
    int res = 1;
    while (t)
    {
        if (t & 1)
            res = res * a % mod;
        a = a * a % mod;
        t >>= 1;
    }
    return res;
}

void add(int u, int v)
{
    e[++num].nxt = head[u];
    e[num].v = v;
    head[u] = num;
}

void dfs1(int x, int fa, int deep)
{
    f[x] = fa, dep[x] = deep;
    for (int i = 0; i <= 50; i++)
    {
        s[x][i] = s[fa][i] + power(dep[x], i);
        s[x][i] %= mod;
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

int lca(int u, int v)
{
    while (top[u] != top[v])
    {
        if (dep[top[u]] < dep[top[v]])
            swap(u, v);
        u = f[top[u]];
    }
    if (dep[u] < dep[v])
        return u;
    return v;
}

signed main()
{
    scanf("%lld", &n);
    for (int i = 1, u, v; i < n; i++)
    {
        scanf("%lld%lld", &u, &v);
        add(u, v), add(v, u);
    }
    dfs1(1, 0, 0), dfs2(1, 1);
    scanf("%lld", &m);
    while (m--)
    {
        int x, y, z;
        scanf("%lld%lld%lld", &x, &y, &z);
        int k = lca(x, y);
        ans = (s[x][z] + s[y][z]) % mod;
        ans -= (s[k][z] + s[f[k]][z]) % mod;
        ans = (ans + mod) % mod;
        printf("%lld\n", ans);
    }
    return 0;
}