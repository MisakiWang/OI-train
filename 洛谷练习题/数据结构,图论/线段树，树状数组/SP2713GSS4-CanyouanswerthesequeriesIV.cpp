#include <bits/stdc++.h>
#define int long long
#define ls (k << 1)
#define rs (k << 1 | 1)
using namespace std;

const int N = 100001;
int a[N], n, m, l, r, op, num;

struct TREE
{
    struct Tree
    {
        int l, r, maxn, sum;
    } t[N << 2];
    void push_up(int k)
    {
        t[k].maxn = max(t[ls].maxn, t[rs].maxn);
        t[k].sum = t[ls].sum + t[rs].sum;
    }
    void build(int l, int r, int k)
    {
        t[k].l = l, t[k].r = r;
        if (l == r)
        {
            t[k].sum = a[l];
            t[k].maxn = a[l];
            return;
        }
        int mid = (l + r) >> 1;
        build(l, mid, ls);
        build(mid + 1, r, rs);
        push_up(k);
    }
    void update(int l, int r, int k)
    {
        if (t[k].l == t[k].r)
        {
            t[k].maxn = sqrt(t[k].maxn);
            t[k].sum = sqrt(t[k].sum);
            return;
        }
        int mid = (t[k].l + t[k].r) >> 1;
        if (l <= mid && t[ls].maxn > 1)
            update(l, r, ls);
        if (r > mid && t[rs].maxn > 1)
            update(l, r, rs);
        push_up(k);
    }
    int find(int l, int r, int k)
    {
        if (t[k].l >= l && t[k].r <= r)
            return t[k].sum;
        int sum = 0, mid = (t[k].l + t[k].r) >> 1;
        if (l <= mid)
            sum += find(l, r, ls);
        if (r > mid)
            sum += find(l, r, rs);
        return sum;
    }
} T;

int read()
{
    int x = 0;
    char c = getchar();
    while (!isdigit(c))
        c = getchar();
    while (isdigit(c))
    {
        x = (x << 3) + (x << 1) + c - '0';
        c = getchar();
    }
    return x;
}

signed main()
{
    while (~scanf("%lld", &n))
    {
        num++;
        memset(T.t, 0, sizeof(T.t));
        for (int i = 1; i <= n; i++)
            a[i] = read();
        m = read();
        T.build(1, n, 1);
        printf("Case #%lld:\n", num);
        while (m--)
        {
            op = read(), l = read(), r = read();
            if (l > r)
                swap(l, r);
            if (op == 0)
                T.update(l, r, 1);
            else
                printf("%lld\n", T.find(l, r, 1));
        }
        puts("");
    }
    return 0;
}