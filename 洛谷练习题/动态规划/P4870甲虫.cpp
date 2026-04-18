#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
#define INF 0x7fffffff
int start = 0;
bool zero = false;
ll n, m;
ll drip[305];
ll dp[305][305][2];
ll fnction(int l)
{
    memset(dp, 0x7f, sizeof(dp));
    dp[start][start][0] = 0;
    dp[start][start][1] = 0;
    for (int k = 2; k <= l; k++)
    {
        for (int i = 1; i <= n - k + 1; i++)
        {
            int j = k + i - 1;
            dp[i][j][0] = min(dp[i + 1][j][0] + (l - k + 1) * (drip[i + 1] - drip[i]), dp[i + 1][j][1] + (l - k + 1) * (drip[j] - drip[i]));
            dp[i][j][1] = min(dp[i][j - 1][1] + (l - k + 1) * (drip[j] - drip[j - 1]), dp[i][j - 1][0] + (l - k + 1) * (drip[j] - drip[i]));
        }
    }
    ll minn = INF;
    for (int i = 1; i <= n - l + 1; i++)
    {
        minn = min(minn, min(dp[i][i + l - 1][0], dp[i][i + l - 1][1]));
    }
    return minn;
}
int main()
{
    scanf("%d %d", &n, &m);
    for (int i = 1; i <= n; i++)
    {
        scanf("%lld", &drip[i]);
        if (drip[i] == 0)
        {
            zero = true;
        }
    }
    if (zero == false)
    {
        drip[++n] = 0;
    }
    sort(drip + 1, drip + n + 1);
    for (int i = 1; i <= n; i++)
    {
        if (drip[i] == 0)
        {
            start = i;
        }
    }
    ll maxn = -1;
    for (int i = 1; i <= n; i++)
    {
        maxn = max(maxn, (m * i - fnction(i)));
    }
    if (zero == false)
    {
        maxn -= m;
    }
    printf("%lld\n", maxn);
    return 0;
}