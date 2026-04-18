#include <bits/stdc++.h>
using namespace std;

int n, m, k[100001], a[100001], t[251], maxn, f[500001], dp[500001];

int main()
{
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i++)
        scanf("%d%d", &k[i], &a[i]);
    for (int i = 1; i <= m; i++)
        scanf("%d", &t[i]), maxn = max(maxn, t[i]);
    f[0] = 1;
    for (int i = 1; i <= n; i++)
    {
        memset(dp, 0, sizeof(dp));
        for (int j = k[i]; j <= maxn; j++)
        {
            if (f[j - k[i]] && !f[j] && dp[j - k[i]] < a[i])
                f[j] = 1, dp[j] = dp[j - k[i]] + 1;
        }
    }
    for (int i = 1; i <= m; i++)
        if (f[t[i]])
            printf("Yes\n");
        else
            printf("No\n");
    return 0;
}