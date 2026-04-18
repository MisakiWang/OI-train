#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 1e6 + 10;
const int mod = 998244353;
int n, m, Q, head[N], num, a[N], r[N], k[N], tot, f[N];
struct edge
{
    int v, nxt;
} e[N << 1];
struct mm
{
    int w, sum, mul, pos, p;
} b[N];

inline int read()
{
    int X = 0, w = 0;
    char ch = 0;
    while (!isdigit(ch))
        w |= ch == '-', ch = getchar();
    while (isdigit(ch))
        X = (X << 3) + (X << 1) + (ch ^ 48), ch = getchar();
    return w ? -X : X;
}

void add(int u, int v)
{
    e[++num].nxt = head[u];
    e[num].v = v;
    head[u] = num;
    r[v]++;
}

void topu()
{
    queue<int> q;
    for (int i = 1; i <= m; i++)
        if (!r[i])
            q.push(i);
    while (!q.empty())
    {
        int u = q.front();
        q.pop();
        k[++tot] = u;
        for (int i = head[u]; i; i = e[i].nxt)
        {
            int v = e[i].v;
            r[v]--;
            if (!r[v])
                q.push(v);
        }
    }
}

void dfs1()
{
    for (int i = m; i >= 1; i--)
    {
        int u = k[i];
        for (int j = head[u]; j; j = e[j].nxt)
        {
            int v = e[j].v;
            b[u].mul = b[u].mul * b[v].mul % mod;
        }
    }
}

void dfs2()
{
    for (int i = 1; i <= m; i++)
    {
        int u = k[i], now = 1;
        for (int j = head[u]; j; j = e[j].nxt)
        {
            int v = e[j].v;
            b[v].sum = (b[v].sum + b[u].sum * now % mod) % mod;
            now = now * b[v].mul % mod;
        }
    }
}

signed main()
{
    n = read();
    for (int i = 1; i <= n; i++)
        a[i] = read();
    m = read();
    for (int i = 1, c; i <= m; i++)
    {
        b[i].p = read();
        if (b[i].p == 1)
            b[i].pos = read(), b[i].w = read(), b[i].mul = 1;
        if (b[i].p == 2)
            b[i].w = read(), b[i].mul = b[i].w;
        if (b[i].p == 3)
        {
            c = read(), b[i].mul = 1;
            for (int j = 1, x; j <= c; j++)
            {
                x = read();
                add(i, x);
            }
        }
    }
    topu();
    dfs1();
    Q = read();
    int now = 1;
    for (int i = 1; i <= Q; i++)
        f[i] = read();
    for (int i = Q; i >= 1; i--)
    {
        int x = f[i];
        b[x].sum = (b[x].sum + now) % mod;
        now = now * b[x].mul % mod;
    }
    for (int i = 1; i <= n; i++)
        a[i] = a[i] * now % mod;
    dfs2();
    for (int i = 1; i <= m; i++)
        if (b[i].p == 1)
        {
            int x = b[i].pos;
            a[x] = (a[x] + b[i].w * b[i].sum % mod) % mod;
        }
    for (int i = 1; i <= n; i++)
        printf("%lld ", a[i]);
    return 0;
}