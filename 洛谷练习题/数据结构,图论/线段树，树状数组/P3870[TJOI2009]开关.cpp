#include <bits/stdc++.h>
#define ls (k << 1)
#define rs (k << 1 | 1)
using namespace std;

const int N = 2e5 + 5;
int n, m;

struct TREE
{
    struct Tree
    {
        int l, r, sum, flag;
    } t[N << 2];

    void pushup(int k)
    {
        t[k].sum = t[ls].sum + t[rs].sum;
    }

    void pushdown(int k)
    {
        t[ls].flag = (t[ls].flag + t[k].flag) % 2;
        t[rs].flag = (t[rs].flag + t[k].flag) % 2;
        if (t[k].flag)
        {
            t[ls].sum = t[ls].r - t[ls].l + 1 - t[ls].sum;
            t[rs].sum = t[rs].r - t[rs].l + 1 - t[rs].sum;
        }
        t[k].flag = 0;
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

    void update(int l, int r, int k)
    {
        if (t[k].l >= l && t[k].r <= r)
        {
            t[k].sum = t[k].r - t[k].l + 1 - t[k].sum;
            t[k].flag = (t[k].flag + 1) % 2;
            return;
        }
        pushdown(k);
        int mid = (t[k].l + t[k].r) >> 1;
        if (l <= mid)
            update(l, r, ls);
        if (r > mid)
            update(l, r, rs);
        pushup(k);
    }

    int find(int l, int r, int k)
    {
        int ans = 0;
        if (t[k].l >= l && t[k].r <= r)
            return t[k].sum;
        pushdown(k);
        int mid = (t[k].l + t[k].r) >> 1;
        if (l <= mid)
            ans += find(l, r, ls);
        if (r > mid)
            ans += find(l, r, rs);
        return ans;
    }
} T;

int main()
{
    scanf("%d%d", &n, &m);
    T.build(1, n, 1);
    for (int i = 1; i <= m; i++)
    {
        int a, b, c;
        scanf("%d%d%d", &a, &b, &c);
        if (!a)
            T.update(b, c, 1);
        else
            printf("%d\n", T.find(b, c, 1));
    }
    return 0;
}