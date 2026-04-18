#include <bits/stdc++.h>
using namespace std;

const int N = 5001;
int dp[5005][5005], n, m, x, y, w, ans;

int main()
{
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i++)
        scanf("%d%d%d", &x, &y, &w), dp[x + 1][y + 1] = w;
    for (int i = 1; i <= N; i++)
        for (int j = 1; j <= N; j++)
            dp[i][j] = dp[i - 1][j] + dp[i][j - 1] - dp[i - 1][j - 1] + dp[i][j];
    for (int i = 0; i <= N - m; i++)
        for (int j = 0; j <= N - m; j++)
            ans = max(ans, dp[i + m][j + m] - dp[i][j + m] - dp[i + m][j] + dp[i][j]);
    printf("%d", ans);
    return 0;
}