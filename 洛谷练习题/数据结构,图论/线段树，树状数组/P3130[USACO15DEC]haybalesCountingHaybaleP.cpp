#include <bits/stdc++.h>
#define int long long
#define ls (k << 1)
#define rs (k << 1 | 1)
using namespace std;

const int N = 2e5 + 5;
int n, q, a[N];

struct TREE
{
    struct Tree
    {
        int l, r, minn, sum, tag;
    } t[N << 2];

    void pushup(int k)
    {
        t[k].sum = t[ls].sum + t[rs].sum;
        t[k].minn = min(t[ls].minn, t[rs].minn);
    }

    void pushdown(int k)
    {
        t[ls].tag += t[k].tag, t[rs].tag += t[k].tag;
        t[ls].sum += (t[ls].r - t[ls].l + 1) * t[k].tag;
        t[rs].sum += (t[rs].r - t[rs].l + 1) * t[k].tag;
        t[ls].minn += t[k].tag, t[rs].minn += t[k].tag;
        t[k].tag = 0;
    }

    void build(int l, int r, int k)
    {
        t[k].l = l, t[k].r = r;
        if (l == r)
        {
            t[k].sum = t[k].minn = a[l];
            return;
        }
        int mid = (l + r) >> 1;
        build(l, mid, ls);
        build(mid + 1, r, rs);
        pushup(k);
    }

    void update(int l, int r, int k, int w)
    {
        if (t[k].l >= l && t[k].r <= r)
        {
            t[k].sum += (t[k].r - t[k].l + 1) * w;
            t[k].minn += w;
            t[k].tag += w;
            return;
        }
        pushdown(k);
        int mid = (t[k].l + t[k].r) >> 1;
        if (l <= mid)
            update(l, r, ls, w);
        if (r > mid)
            update(l, r, rs, w);
        pushup(k);
        return;
    }

    int findsum(int l, int r, int k)
    {
        int ans = 0;
        if (t[k].l >= l && t[k].r <= r)
            return t[k].sum;
        int mid = (t[k].l + t[k].r) >> 1;
        pushdown(k);
        if (l <= mid)
            ans += findsum(l, r, ls);
        if (r > mid)
            ans += findsum(l, r, rs);
        pushup(k);
        return ans;
    }

    int findmin(int l, int r, int k)
    {
        int ans = 1e9;
        if (t[k].l >= l && t[k].r <= r)
            return t[k].minn;
        int mid = (t[k].l + t[k].r) >> 1;
        pushdown(k);
        if (l <= mid)
            ans = min(ans, findmin(l, r, ls));
        if (r > mid)
            ans = min(ans, findmin(l, r, rs));
        pushup(k);
        return ans;
    }
} T;

signed main()
{
    scanf("%lld%lld", &n, &q);
    for (int i = 1; i <= n; i++)
        scanf("%lld", &a[i]);
    T.build(1, n, 1);
    while (q--)
    {
        char op;
        int x, y, z;
        cin >> op;
        if (op == 'M')
        {
            scanf("%lld%lld", &x, &y);
            printf("%lld\n", T.findmin(x, y, 1));
        }
        if (op == 'P')
        {
            scanf("%lld%lld%lld", &x, &y, &z);
            T.update(x, y, 1, z);
        }
        if (op == 'S')
        {
            scanf("%lld%lld", &x, &y);
            printf("%lld\n", T.findsum(x, y, 1));
        }
    }
    return 0;
}