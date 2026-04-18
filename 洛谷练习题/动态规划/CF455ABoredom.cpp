#include <bits/stdc++.h>
using namespace std;

unsigned long long n, a[100001], dp[100001][5], nm[100001], maxn;

int main()
{
    scanf("%llu", &n);
    for (int i = 1; i <= n; i++)
    {
        scanf("%llu", &a[i]);
        maxn = max(maxn, a[i]);
        nm[a[i]]++;
    }
    dp[1][1] = nm[1];
    for (int i = 1; i <= maxn; i++)
    {
        dp[i][0] = max(dp[i - 1][0], dp[i - 1][1]);
        dp[i][1] = dp[i - 1][0] + i * nm[i];
    }
    printf("%llu", max(dp[maxn][0], dp[maxn][1]));
    return 0;
}