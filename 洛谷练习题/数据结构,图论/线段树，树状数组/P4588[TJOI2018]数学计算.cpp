#include <bits/stdc++.h>
#define maxn 1000001
#define int long long
using namespace std;

int tre[maxn << 2], mod, t, n, op, pos;
void push_up(int p) { tre[p] = tre[p << 1] * tre[p << 1 | 1] % mod; }

void build(int l, int r, int p)
{
    if (l == r)
    {
        tre[p] = 1;
        return;
    }
    int mid = (l + r) >> 1;
    build(l, mid, p << 1);
    build(mid + 1, r, p << 1 | 1);
    push_up(p);
}

void update(int k, int n, int l, int r, int p)
{
    if (l == r)
    {
        tre[p] = n;
        return;
    }
    int mid = (l + r) >> 1;
    if (k <= mid)
        update(k, n, l, mid, p << 1);
    if (k > mid)
        update(k, n, mid + 1, r, p << 1 | 1);
    push_up(p);
}

int quary(int nl, int nr, int l, int r, int p)
{
    int ans = 1;
    if (nl <= l && nr >= r)
        return tre[p];
    int mid = (r + l) >> 1;
    if (nl <= mid)
        ans *= quary(nl, nr, l, mid, p << 1) % mod;
    if (nr > mid)
        ans *= quary(nl, nr, mid + 1, r, p << 1 | 1) % mod;
    return ans % mod;
}

signed main()
{
    scanf("%lld", &t);
    while (t--)
    {
        scanf("%lld%lld", &n, &mod);
        build(1, n, 1);
        for (int i = 1; i <= n; i++)
        {
            scanf("%lld%lld", &op, &pos);
            if (op == 1)
                update(i, pos, 1, n, 1), printf("%lld\n", quary(1, i, 1, n, 1) % mod);
            if (op == 2)
                update(pos, 1, 1, n, 1), printf("%lld\n", quary(1, i, 1, n, 1) % mod);
        }
    }
    return 0;
}