#include <bits/stdc++.h>
#define ls (k << 1)
#define rs (k << 1 | 1)
using namespace std;

const int N = 1e6 + 10;
int n, m;
struct TREE
{
    struct Tree
    {
        int l, r, suml, sumr;
    } t[N << 2];

    void build(int l, int r, int k)
    {
        t[k].l = l, t[k].r = r;
        if (l == r)
            return;
        int mid = (l + r) >> 1;
        build(l, mid, ls);
        build(mid + 1, r, rs);
    }

    void update1(int x, int k)
    {
        if (t[k].l == t[k].r)
        {
            t[k].suml++;
            return;
        }
        if (x > t[ls].r)
            update1(x, rs);
        else
            update1(x, ls);
        t[k].suml = t[ls].suml + t[rs].suml;
    }

    void update2(int x, int k)
    {
        if (t[k].l == t[k].r)
        {
            t[k].sumr++;
            return;
        }
        if (x > t[ls].r)
            update2(x, rs);
        else
            update2(x, ls);
        t[k].sumr = t[ls].sumr + t[rs].sumr;
    }

    int find1(int l, int r, int k)
    {
        if (r < t[k].l || l > t[k].r)
            return 0;
        if (r >= t[k].r && l <= t[k].l)
            return t[k].suml;
        return find1(l, r, ls) + find1(l, r, rs);
    }

    int find2(int l, int r, int k)
    {
        if (r < t[k].l || l > t[k].r)
            return 0;
        if (r >= t[k].r && l <= t[k].l)
            return t[k].sumr;
        return find2(l, r, ls) + find2(l, r, rs);
    }
} T;

int main()
{
    scanf("%d%d", &n, &m);
    T.build(1, n, 1);
    for (int i = 1, op, l, r; i <= m; i++)
    {
        scanf("%d%d%d", &op, &l, &r);
        if (op == 1)
            T.update1(l, 1), T.update2(r, 1);
        else
            printf("%d\n", T.find1(1, r, 1) - T.find2(1, l - 1, 1));
    }
    return 0;
}