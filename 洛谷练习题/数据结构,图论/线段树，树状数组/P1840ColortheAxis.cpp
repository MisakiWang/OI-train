#include <bits/stdc++.h>
#define ls (k << 1)
#define rs (k << 1 | 1)
using namespace std;

const int N = 200001;
int n, m;
struct TREE
{
    struct tree
    {
        int l, r, sum;
    } t[N << 2];
    void push_up(int k)
    {
        t[k].sum = t[ls].sum + t[rs].sum;
    }
    void build(int l, int r, int k)
    {
        t[k].l = l, t[k].r = r;
        if (l == r)
        {
            t[k].sum = 1;
            return;
        }
        int mid = (l + r) >> 1;
        build(l, mid, ls);
        build(mid + 1, r, rs);
        push_up(k);
    }
    void update(int l, int r, int k)
    {
        if (!t[k].sum)
            return;
        if (t[k].l == t[k].r)
        {
            t[k].sum = 0;
            return;
        }
        int mid = (t[k].l + t[k].r) >> 1;
        if (l <= mid && t[ls].sum)
            update(l, r, ls);
        if (r > mid && t[rs].sum)
            update(l, r, rs);
        push_up(k);
    }
} T;

int main()
{
    scanf("%d%d", &n, &m);
    T.build(1, n, 1);
    for (int i = 1, l, r; i <= m; i++)
    {
        scanf("%d%d", &l, &r);
        T.update(l, r, 1);
        printf("%d\n", T.t[1].sum);
    }
    return 0;
}