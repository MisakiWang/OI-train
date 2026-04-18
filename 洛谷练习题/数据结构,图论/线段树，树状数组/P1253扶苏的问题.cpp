#include <bits/stdc++.h>
#define ls (k << 1)
#define rs (k << 1 | 1)
#define int long long
using namespace std;

const int N = 1e6 + 6;
const int inf = 1e15 + 1;
int n, q, a[N], op, l, r, x;

struct TREE
{
    struct Tree
    {
        int l, r, mx, lz, ad;
    } t[N << 2];

    void pushup(int k)
    {
        t[k].mx = max(t[ls].mx, t[rs].mx);
    }

    void build(int l, int r, int k)
    {
        t[k].l = l, t[k].r = r;
        t[k].lz = inf;
        t[k].ad = 0;
        if (l == r)
        {
            t[k].mx = a[l];
            return;
        }
        int mid = (l + r) >> 1;
        build(l, mid, ls);
        build(mid + 1, r, rs);
        pushup(k);
    }

    void pushdown(int k)
    {
        if (t[k].lz != inf)
        {
            t[ls].mx = t[rs].mx = t[k].lz;
            t[ls].lz = t[rs].lz = t[k].lz;
            t[ls].ad = t[rs].ad = 0;
        }
        t[ls].mx += t[k].ad, t[rs].mx += t[k].ad;
        t[ls].ad += t[k].ad, t[rs].ad += t[k].ad;
        t[k].ad = 0;
        t[k].lz = inf;
    }

    void update1(int l, int r, int k, int a)
    {
        if (t[k].l >= l && t[k].r <= r)
        {
            t[k].mx += a;
            t[k].ad += a;
            return;
        }
        pushdown(k);
        int mid = (t[k].l + t[k].r) >> 1;
        if (l <= mid)
            update1(l, r, ls, a);
        if (r > mid)
            update1(l, r, rs, a);
        pushup(k);
    }

    void update2(int l, int r, int k, int a)
    {
        if (t[k].l >= l && t[k].r <= r)
        {
            t[k].mx = a;
            t[k].lz = a;
            t[k].ad = 0;
            return;
        }
        pushdown(k);
        int mid = (t[k].l + t[k].r) >> 1;
        if (l <= mid)
            update2(l, r, ls, a);
        if (r > mid)
            update2(l, r, rs, a);
        pushup(k);
    }

    int find(int l, int r, int k)
    {
        int ans = -inf;
        if (t[k].l >= l && t[k].r <= r)
            return t[k].mx;
        int mid = (t[k].l + t[k].r) >> 1;
        pushdown(k);
        if (l <= mid)
            ans = max(ans, find(l, r, ls));
        if (r > mid)
            ans = max(ans, find(l, r, rs));
        return ans;
    }
} T;

signed main()
{
    scanf("%lld%lld", &n, &q);
    for (int i = 1; i <= n; i++)
        scanf("%lld", &a[i]);
    T.build(1, n, 1);
    for (int i = 1; i <= q; i++)
    {
        scanf("%lld", &op);
        if (op == 1)
        {
            scanf("%lld%lld%lld", &l, &r, &x);
            T.update2(l, r, 1, x);
        }
        if (op == 2)
        {
            scanf("%lld%lld%lld", &l, &r, &x);
            T.update1(l, r, 1, x);
        }
        if (op == 3)
        {
            scanf("%lld%lld", &l, &r);
            printf("%lld\n", T.find(l, r, 1));
        }
    }
    return 0;
}