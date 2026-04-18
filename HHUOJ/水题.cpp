#include <bits/stdc++.h>
#define ls (k << 1)
#define rs (k << 1 | 1)
#define LL long long
using namespace std;

const int N = 1e5 + 5;
int n, q, T, pre[N], aft[N];
LL a[N];

inline LL read()
{
    LL X = 0, w = 0;
    char ch = 0;
    while (!isdigit(ch))
    {
        w |= ch == '-', ch = getchar();
    }
    while (isdigit(ch))
        X = (X << 3) + (X << 1) + (ch ^ 48), ch = getchar();
    return w ? -X : X;
}

inline void write(LL x)
{
    if (x < 0)
        putchar('-'), x = -x;
    if (x > 9)
        write(x / 10);
    putchar(x % 10 + '0');
}

LL gcd(LL a, LL b)
{
    return !b ? a : gcd(b, a % b);
}

struct TREE
{
    struct Tree
    {
        int l, r;
        LL g;
    } t[N << 4];

    void pushup(int k)
    {
        t[k].g = gcd(t[ls].g, t[rs].g);
    }

    void build(int l, int r, int k)
    {
        t[k].l = l, t[k].r = r;
        if (l == r)
        {
            t[k].g = a[l];
            return;
        }
        int mid = (l + r) >> 1;
        build(l, mid, ls);
        build(mid + 1, r, rs);
        pushup(k);
    }

    LL find(int l, int r, int k)
    {
        LL ans = 0;
        if (t[k].l >= l && t[k].r <= r)
            return t[k].g;
        int mid = (t[k].l + t[k].r) >> 1;
        if (l <= mid)
            ans = gcd(ans, find(l, r, ls));
        if (r > mid)
            ans = gcd(ans, find(l, r, rs));
        return ans;
    }
} TR;

bool check(int l, int r)
{
    return TR.find(l, r, 1) < T;
}

int main()
{
    scanf("%d%d%d", &n, &q, &T);
    for (int i = 1; i <= n; i++)
        a[i] = read();
    TR.build(1, n, 1);
    for (int i = 1; i <= n; i++)
    {
        int l = 1, r = i, ans = (l + r) >> 1;
        while (l <= r)
        {
            int mid = (l + r) >> 1;
            if (check(mid, i))
                l = mid + 1;
            else
            {
                r = mid - 1;
                ans = mid;
            }
        }
        pre[i] = i - ans + 1;
        l = i, r = n, ans = (l + r) >> 1;
        while (l <= r)
        {
            int mid = (l + r) >> 1;
            if (check(i, mid))
                r = mid - 1;
            else
            {
                ans = mid;
                l = mid + 1;
            }
        }
        aft[i] = ans - i + 1;
    }
    for (int i = 1; i <= n; i++)
        pre[i] += pre[i - 1];
    for (int i = n; i >= 1; i--)
        aft[i] += aft[i + 1];
    while (q--)
    {
        LL c;
        c = read();
        if (T == 1)
        {
            write(n * (n - 1) / 2);
            printf("\n");
            continue;
        }
        write(pre[c - 1] + aft[c + 1]);
        printf("\n");
    }
    return 0;
}