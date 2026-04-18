#include <bits/stdc++.h>
using namespace std;

const int N = 300000;
int n, a[N], dp[60][N], ans;

int main()
{
    scanf("%d", &n);
    for (int i = 1, a; i <= n; i++)
        scanf("%d", &a), dp[a][i] = i + 1;
    for (int i = 2; i <= 58; i++)
        for (int j = 1; j <= n; j++)
        {
            if (!dp[i][j])
                dp[i][j] = dp[i - 1][dp[i - 1][j]];
            if (dp[i][j])
                ans = i;
        }
    return printf("%d", ans), 0;
}