#include <bits/stdc++.h>
#define int long long
#define ls (k << 1)
#define rs (k << 1 | 1)
using namespace std;

const int N = 500001;
int a[N], n, m;
struct TREE
{
    struct Tree
    {
        int l, r, sum, num;
    } t[N << 2];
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
            t[k].sum = a[l];
            if (l <= n)
                t[k].num = 1;
            return;
        }
        int mid = (l + r) >> 1;
        build(l, mid, ls);
        build(mid + 1, r, rs);
        push_up(k);
    }
    void cd(int x, int y, int k)
    {
        if (t[k].l == t[k].r)
        {
            t[k].sum -= y;
            return;
        }
        int mid = (t[k].l + t[k].r) >> 1;
        if (x <= mid)
            cd(x, y, ls);
        else
            cd(x, y, rs);
        push_up(k);
    }
    void id(int x, int y, int k)
    {
        if (t[k].l == t[k].r)
        {
            t[k].sum = y;
            t[k].num = 1;
            return;
        }
        int mid = (t[k].l + t[k].r) >> 1;
        if (x <= mid)
            id(x, y, ls);
        else
            id(x, y, rs);
        push_up(k);
    }
    void dd(int x, int k)
    {
        if (t[k].l == t[k].r)
        {
            t[k].sum = 0;
            t[k].num = 0;
            return;
        }
        if (x <= t[ls].num)
            dd(x, ls);
        else
            dd(x - t[ls].num, rs);
        push_up(k);
    }
} T;

signed main()
{
    scanf("%lld%lld", &n, &m);
    for (int i = 1; i <= n; i++)
        scanf("%lld", &a[i]);
    T.build(1, 5e5, 1);
    for (int i = 1, x, y; i <= m; i++)
    {
        char a;
        cin >> a;
        if (a == 'Q')
            printf("%lld\n", T.t[1].sum);
        if (a == 'C')
        {
            scanf("%lld%lld", &x, &y);
            T.cd(x, y, 1);
        }
        if (a == 'I')
        {
            scanf("%lld%lld", &x, &y);
            T.id(x, y, 1);
        }
        if (a == 'D')
        {
            scanf("%lld", &x);
            T.dd(x, 1);
        }
    }
    return 0;
}