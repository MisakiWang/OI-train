#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 5;
int f[N], T, a[N], dp[N], n;

int main()
{
    scanf("%d", &T);
    while (T--)
    {
        int ans = 0;
        memset(f, 0, sizeof(f));
        memset(dp, 0, sizeof(dp));
        scanf("%d", &n);
        for (int i = 1; i <= n; i++)
            scanf("%d", &a[i]);
        for (int i = 1; i <= n; i++)
        {
            if (a[i] == 1)
            {
                f[i] = dp[1] = 1;
                continue;
            }
            f[i] = max(f[i], dp[1] + 1);
            for (int j = 2; j <= sqrt(a[i]); j++)
            {
                if (a[i] % j == 0)
                {
                    f[i] = max(f[i], dp[j] + 1);
                    f[i] = max(f[i], dp[a[i] / j] + 1);
                }
            }
            dp[a[i]] = max(dp[a[i]], f[i]);
        }
        for (int i = 1; i <= n; i++)
            ans = max(ans, f[i]);
        printf("%d\n", ans);
    }
    return 0;
}