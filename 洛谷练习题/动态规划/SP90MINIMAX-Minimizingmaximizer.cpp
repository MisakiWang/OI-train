#include <bits/stdc++.h>
#define ls (k << 1)
#define rs (k << 1 | 1)
using namespace std;

const int N = 50001;
const int M = 5e5 + 5;
int g, n, m;

struct TREE
{
    struct Tree
    {
        int l, r, minn;
    } t[N << 2];

    void build(int l, int r, int k)
    {
        t[k].l = l, t[k].r = r;
        if (l == r)
        {
            t[k].minn = 1e9;
            return;
        }
        int mid = (l + r) >> 1;
        build(l, mid, ls);
        build(mid + 1, r, rs);
        pushup(k);
    }

    void pushup(int k)
    {
        t[k].minn = min(t[ls].minn, t[rs].minn);
    }

    void update(int l, int r, int k, int o)
    {
        if (t[k].l >= l && t[k].r <= r)
        {
            t[k].minn = min(t[k].minn, o);
            return;
        }
        int mid = (t[k].l + t[k].r) >> 1;
        if (l <= mid)
            update(l, r, ls, o);
        if (r > mid)
            update(l, r, rs, o);
        pushup(k);
    }

    int query(int l, int r, int k)
    {
        int ans = 1e9;
        if (t[k].l >= l && t[k].r <= r)
            return t[k].minn;
        int mid = (t[k].l + t[k].r) >> 1;
        if (l <= mid)
            ans = min(ans, query(l, r, ls));
        if (r > mid)
            ans = min(ans, query(l, r, rs));
        return ans;
        pushup(k);
    }
} T;

int main()
{
    scanf("%d", &g);
    while (g--)
    {
        scanf("%d%d", &n, &m);
        T.build(1, n, 1);
        T.update(1, 1, 1, 0);
        for (int i = 1, u, v; i <= m; i++)
        {
            scanf("%d%d", &u, &v);
            T.update(v, v, 1, T.query(u, v, 1) + 1);
        }
        printf("%d\n", T.query(n, n, 1));
    }
    return 0;
}