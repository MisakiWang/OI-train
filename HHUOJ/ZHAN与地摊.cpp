#include <bits/stdc++.h>
using namespace std;

const int N = 1e6 + 6;
int n, m, k, a[N], b[N], dp[N], ans1, ans2;

int main()
{
    memset(dp, -1, sizeof(dp));
    scanf("%d%d%d", &n, &m, &k);
    for (int i = 1; i <= n; i++)
        scanf("%d", &a[i]);
    for (int i = 1; i <= m; i++)
        scanf("%d", &b[i]);
    dp[0] = 0;
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= m; j++)
        {
            for (int g = k; g >= a[i] - b[j]; g--)
            {
                if (dp[g - (a[i] - b[j])] != -1)
                    dp[g] = max(dp[g], dp[g - (a[i] - b[j])] + 1);
            }
        }
        for (int j = a[i]; j <= k; j++)
        {
            if (dp[j - a[i]] != -1)
                dp[j] = max(dp[j], dp[j - a[i]] + 1);
        }
    }
    for (int i = k; i >= 0; i--)
        ans1 = max(ans1, dp[i]);
    for (int i = k; i >= 0; i--)
        if (dp[i] == ans1)
            ans2 = k - i;
    printf("%d %d\n", ans1, ans2);
    return 0;
}