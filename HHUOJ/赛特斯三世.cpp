#include <bits/stdc++.h>
using namespace std;

const int N = 2e5 + 5;
long long m, n, maxh, minh, a[N], ans;

int main()
{
    scanf("%lld", &m);
    while (m--)
    {
        long long l = 0, r = 0, lmin = 0, lmax = 0;
        scanf("%lld%lld%lld", &n, &minh, &maxh);
        for (int i = 1; i <= n; i++)
            scanf("%lld", &a[i]);
        while (r <= n)
        {
            r++;
            if (a[r] > maxh || a[r] < minh)
            {
                l = r;
                lmin = lmax = r;
                continue;
            }
            if (a[r] == minh)
                lmin = r;
            if (a[r] == maxh)
                lmax = r;
            // if (lmin != l && lmax != l)
            ans = ans + min(lmin, lmax) - l;
        }
    }
    printf("%lld\n", ans);
    return 0;
}