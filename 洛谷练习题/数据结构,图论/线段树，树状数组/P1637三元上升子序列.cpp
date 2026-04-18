#include <bits/stdc++.h>
#define int long long
#define ls (k << 1)
#define rs (k << 1 | 1)
using namespace std;

const int N = 3e4 + 4;
int n, rk[N], cnt, l[N], r[N];
struct node
{
    int w, id;
} nd[N];

struct TREE
{
    struct Tree
    {
        int l, r, sum;
    } t[N << 2];

    void pushup(int k)
    {
        t[k].sum = t[ls].sum + t[rs].sum;
    }

    void build(int l, int r, int k)
    {
        t[k].l = l, t[k].r = r;
        if (l == r)
            return;
        int mid = (l + r) >> 1;
        build(l, mid, ls);
        build(mid + 1, r, rs);
    }

    void update(int pos, int k)
    {
        if (t[k].l == t[k].r)
        {
            t[k].sum++;
            return;
        }
        int mid = (t[k].l + t[k].r) >> 1;
        if (pos <= mid)
            update(pos, ls);
        if (pos > mid)
            update(pos, rs);
        pushup(k);
    }

    int find(int l, int r, int k)
    {
        int ans = 0;
        if (t[k].l >= l && t[k].r <= r)
            return t[k].sum;
        int mid = (t[k].l + t[k].r) >> 1;
        if (l <= mid)
            ans += find(l, r, ls);
        if (r > mid)
            ans += find(l, r, rs);
        return ans;
    }
} T;

bool cmp(node x, node y) { return x.w < y.w; }

signed main()
{
    scanf("%lld", &n);
    for (int i = 1; i <= n; i++)
        scanf("%lld", &nd[i].w), nd[i].id = i;
    sort(nd + 1, nd + 1 + n, cmp);
    T.build(1, n, 1);
    for (int i = 1; i <= n; i++)
    {
        if (nd[i].w > nd[i - 1].w)
            cnt++;
        rk[nd[i].id] = cnt;
    }
    for (int i = 1; i <= n; i++)
    {
        if (rk[i] > 1)
            l[i] = T.find(1, rk[i] - 1, 1);
        T.update(rk[i], 1);
    }
    memset(T.t, 0, sizeof(T.t));
    T.build(1, n, 1);
    for (int i = n; i >= 1; i--)
    {
        if (rk[i] < n)
            r[i] = T.find(rk[i] + 1, n, 1);
        T.update(rk[i], 1);
    }
    int ans = 0;
    for (int i = 1; i <= n; i++)
        ans += (l[i] * r[i]);
    return printf("%lld", ans), 0;
}