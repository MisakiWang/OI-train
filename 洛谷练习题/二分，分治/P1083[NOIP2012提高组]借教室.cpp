#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 1e6 + 6;
int n, m, a[N], pre[N], l, r, ans;
struct node
{
    int l, r, w;
} nd[N];

bool check(int x)
{
    memset(pre, 0, sizeof(pre));
    for (int i = 1; i <= x; i++)
        pre[nd[i].l] += nd[i].w, pre[nd[i].r + 1] -= nd[i].w;
    int sum = 0;
    for (int i = 1; i <= n; i++)
    {
        sum += pre[i];
        if (sum > a[i])
            return false;
    }
    return true;
}

signed main()
{
    scanf("%lld%lld", &n, &m);
    for (int i = 1; i <= n; i++)
        scanf("%lld", &a[i]);
    for (int i = 1, d, s, t; i <= m; i++)
        scanf("%lld%lld%lld", &nd[i].w, &nd[i].l, &nd[i].r);
    if (check(m))
        return printf("0"), 0;
    l = 1, r = m;
    while (l <= r)
    {
        int mid = (l + r) >> 1;
        if (check(mid))
            l = mid + 1;
        else
            r = mid - 1, ans = mid;
    }
    return printf("-1\n%lld", ans), 0;
}