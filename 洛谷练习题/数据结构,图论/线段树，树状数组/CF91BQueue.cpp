#include <bits/stdc++.h>
#define int long long
#define ls (k << 1)
#define rs (k << 1 | 1)
using namespace std;

const int N = 1e5 + 5;
int n, a[N];

struct TREE
{
    struct Tree
    {
        int l, r, w;
    } t[N << 2];

    void pushup(int k)
    {
        t[k].w = min(t[ls].w, t[rs].w);
    }

    void build(int l, int r, int k)
    {
        t[k].l = l, t[k].r = r;
        if (l == r)
        {
            t[k].w = a[l];
            return;
        }
        int mid = (l + r) >> 1;
        build(l, mid, ls);
        build(mid + 1, r, rs);
        pushup(k);
    }

    int find(int l, int r, int k, int o)
    {
        int ans = -1;
        if (t[k].w >= o)
            return -1;
        if (t[k].l == t[k].r)
            return t[k].l;
        int mid = (t[k].l + t[k].r) >> 1;
        if (r > mid)
            ans = find(l, r, rs, o);
        if (ans != -1)
            return ans;
        else
            ans = find(l, r, ls, o);
    }
} T;

signed main()
{
    scanf("%lld", &n);
    for (int i = 1; i <= n; i++)
        scanf("%lld", &a[i]);
    T.build(1, n, 1);
    for (int i = 1; i <= n; i++)
    {
        int ans = 0;
        ans = T.find(i, n, 1, a[i]);
        if (ans <= i)
            printf("-1 ");
        else
            printf("%lld ", ans - i - 1);
    }
    return 0;
}