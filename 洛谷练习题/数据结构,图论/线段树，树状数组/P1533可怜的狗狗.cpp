#include <bits/stdc++.h>
using namespace std;

const int N = 3e5 + 1;
int n, m, q, a[N], b[N], t[N], ls[N << 5], rs[N << 5], tot[N << 5], cnt;

int build(int l, int r)
{
    int rt = ++cnt, mid = (l + r) >> 1;
    if (l < r)
    {
        ls[rt] = build(l, mid);
        rs[rt] = build(mid + 1, r);
    }
    return rt;
}

int update(int pre, int l, int r, int x)
{
    int rt = ++cnt, mid = (l + r) >> 1;
    ls[rt] = ls[pre], rs[rt] = rs[pre], tot[rt] = tot[pre] + 1;
    if (l < r)
    {
        if (x <= mid)
            ls[rt] = update(ls[pre], l, mid, x);
        else
            rs[rt] = update(rs[pre], mid + 1, r, x);
    }
    return rt;
}

int query(int u, int v, int l, int r, int k)
{
    if (l >= r)
        return l;
    int mid = (l + r) >> 1, x = tot[ls[v]] - tot[ls[u]];
    if (x >= k)
        return query(ls[u], ls[v], l, mid, k);
    else
        return query(rs[u], rs[v], mid + 1, r, k - x);
}

int main()
{
    scanf("%d%d", &n, &q);
    for (int i = 1; i <= n; i++)
        scanf("%d", &a[i]), b[i] = a[i];
    sort(b + 1, b + 1 + n);
    m = unique(b + 1, b + 1 + n) - b - 1;
    t[0] = build(1, m);
    for (int i = 1; i <= n; i++)
    {
        int num = lower_bound(b + 1, b + 1 + m, a[i]) - b;
        t[i] = update(t[i - 1], 1, m, num);
    }
    while (q--)
    {
        int x, y, z;
        scanf("%d%d%d", &x, &y, &z);
        int num = query(t[x - 1], t[y], 1, m, z);
        printf("%d\n", b[num]);
    }
    return 0;
}