#include <bits/stdc++.h>
#define int long long
using namespace std;

const int maxn = 1000010;
int n, m, a[maxn], op, l, r, p, s;

struct tree
{
    int suml, sumr, sum, tot;
} tre[maxn << 2];

void push_up(int p, int l, int r)
{
    tre[p].sum = max(max(tre[p << 1].sum, tre[p << 1 | 1].sum), tre[p << 1].sumr + tre[p << 1 | 1].suml);
    tre[p].tot = tre[p << 1].tot + tre[p << 1 | 1].tot;
    tre[p].suml = max(tre[p << 1].suml, tre[p << 1].tot + tre[p << 1 | 1].suml);
    tre[p].sumr = max(tre[p << 1 | 1].sumr, tre[p << 1 | 1].tot + tre[p << 1].sumr);
}

void build(int p, int l, int r)
{
    if (l == r)
    {
        tre[p].sum = tre[p].suml = tre[p].sumr = tre[p].tot = a[l];
        return;
    }
    int mid = (l + r) >> 1;
    build(p << 1, l, mid);
    build(p << 1 | 1, mid + 1, r);
    push_up(p, l, r);
}

tree quary(int p, int l, int r, int nl, int nr)
{
    if (nl <= l && nr >= r)
        return tre[p];
    int mid = (l + r) >> 1;
    if (nl > mid)
        return quary(p << 1 | 1, mid + 1, r, nl, nr);
    if (nr <= mid)
        return quary(p << 1, l, mid, nl, nr);
    tree sonl = quary(p << 1, l, mid, nl, nr), sonr = quary(p << 1 | 1, mid + 1, r, nl, nr), ans;
    ans.tot = sonl.tot + sonr.tot;
    ans.sum = max(max(sonl.sum, sonr.sum), sonl.sumr + sonr.suml);
    ans.suml = max(sonl.suml, sonl.tot + sonr.suml);
    ans.sumr = max(sonr.sumr, sonr.tot + sonl.sumr);
    return ans;
}

void update(int p, int l, int r, int a, int k)
{
    if (l == r && l == a)
    {
        tre[p].sum = tre[p].suml = tre[p].sumr = tre[p].tot = k;
        return;
    }
    int mid = (l + r) >> 1;
    if (a <= mid)
        update(p << 1, l, mid, a, k);
    if (a > mid)
        update(p << 1 | 1, mid + 1, r, a, k);
    push_up(p, l, r);
}

signed main()
{
    scanf("%lld%lld", &n, &m);
    for (int i = 1; i <= n; i++)
        scanf("%lld", &a[i]);
    build(1, 1, n);
    while (m--)
    {
        scanf("%lld", &op);
        if (op == 1)
        {
            scanf("%lld%lld", &l, &r);
            if (r < l)
                swap(l, r);
            printf("%lld\n", quary(1, 1, n, l, r).sum);
        }
        if (op == 2)
        {
            scanf("%lld%lld", &p, &s);
            update(1, 1, n, p, s);
        }
    }
    return 0;
}