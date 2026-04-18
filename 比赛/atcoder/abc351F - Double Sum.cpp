#include <bits/stdc++.h>
#define ls (k << 1)
#define rs (k << 1 | 1)
#define int long long
using namespace std;

const int N = 4e5 + 5;
int n, a[N], p[N], ans;
struct bi
{
    int x, id;
} b[N];

bool cmp(bi x, bi y)
{
    if (x.x == y.x)
        return x.id < y.id;
    return x.x < y.x;
}

struct TREE
{
    struct Tree
    {
        int l, r, sum, num;
    } t[N << 4];

    void push_up(int k)
    {
        t[k].sum = t[ls].sum + t[rs].sum;
        t[k].num = t[ls].num + t[rs].num;
    }

    void build(int l, int r, int k)
    {
        t[k].l = l, t[k].r = r;
        if (l == r)
        {
            t[k].sum = t[k].num = 0;
            return;
        }
        int mid = (l + r) >> 1;
        build(l, mid, ls);
        build(mid + 1, r, rs);
        push_up(k);
    }

    void update(int x, int y, int k)
    {
        if (t[k].l == t[k].r)
        {
            t[k].sum = y;
            t[k].num = 1;
            return;
        }
        int mid = (t[k].l + t[k].r) >> 1;
        if (x <= mid)
            update(x, y, ls);
        else
            update(x, y, rs);
        push_up(k);
    }

    int find1(int l, int r, int k)
    {
        int tot = 0;
        if (t[k].l >= l && t[k].r <= r)
            return t[k].sum;
        int mid = (t[k].l + t[k].r) >> 1;
        if (l <= mid)
            tot += find1(l, r, ls);
        if (r > mid)
            tot += find1(l, r, rs);
        return tot;
    }

    int find2(int l, int r, int k)
    {
        int tot = 0;
        if (t[k].l >= l && t[k].r <= r)
            return t[k].num;
        int mid = (t[k].l + t[k].r) >> 1;
        if (l <= mid)
            tot += find2(l, r, ls);
        if (r > mid)
            tot += find2(l, r, rs);
        return tot;
    }
} T;

signed main()
{
    scanf("%lld", &n);
    T.build(1, n, 1);

    for (int i = 1; i <= n; i++)
    {
        scanf("%lld", &a[i]);
        b[i].x = a[i];
        b[i].id = i;
    }
    sort(b + 1, b + 1 + n, cmp);
    for (int i = 1; i <= n; i++)
        p[b[i].id] = i;
    for (int i = 1; i <= n; i++)
    {
        ans += a[i] * (T.find2(1, p[i], 1)) - T.find1(1, p[i], 1);
        T.update(p[i], a[i], 1);
    }
    printf("%lld", ans);
}