#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 1e5 + 5;
int T, n, x, a[N], ans = -1;

int find(int cnt)
{
    int sum = 0, cur = 0;
    for (int i = 1; i <= n; i++)
    {
        cur ^= a[i];
        if ((cur | cnt) == cnt)
        {
            sum++;
            cur = 0;
        }
    }
    if (cur)
        return -1;
    return sum;
}

signed main()
{
    scanf("%lld", &T);
    while (T--)
    {
        ans = -1;
        scanf("%lld%lld", &n, &x);
        for (int i = 1; i <= n; i++)
            scanf("%lld", &a[i]);
        ans = max(ans, find(x));
        for (int i = 29; i >= 0; i--)
        {
            if ((x >> i) & 1)
            {
                int now = x ^ (1 << i);
                for (int j = i - 1; j >= 0; j--)
                    if (((now >> j) & 1) == 0)
                        now = now ^ (1 << j), ans = max(ans, find(now));
            }
        }
        printf("%lld\n", ans);
    }
}