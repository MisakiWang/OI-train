#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 1e6 + 6;
int a[N], sum[N], n, m;

bool cmp(int x, int y) { return x > y; }

signed main()
{
    scanf("%lld%lld", &n, &m);
    for (int i = 1; i <= n; i++)
        scanf("%lld", &a[i]);
    sort(a + 1, a + 1 + n, cmp);
    for (int i = 1; i <= n; i++)
        sum[i] = sum[i - 1] + a[i];
    while (m--)
    {
        int l, r;
        scanf("%lld%lld", &l, &r);
        printf("%lld\n", sum[r] - sum[l - 1]);
    }
    return 0;
}