#include <bits/stdc++.h>
using namespace std;

const int N = 2e6 + 6;
const int M = 5e3 + 5;
int n, m, a[N], nxt[N], dp[M], pre[2][M], ndp[M];

int main()
{
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i++)
        scanf("%d", &a[i]);
    nxt[n + 1] = n + 1;
    for (int i = n; i >= 1; i--)
    {
        if (a[i] == 0)
            nxt[i] = i;
        else
            nxt[i] = nxt[i + 1];
    }
    // for (int i = 1; i <= m; i++)
    //     dp[i] = -1e9;
    // dp[0] = 0;
    int l = nxt[1], cnt = 0;
    while (l <= n)
    {
        cnt++;
        int r = nxt[l + 1];
        for (int i = 0; i <= cnt; i++)
            pre[0][i] = pre[1][i] = 0, ndp[i] = 0;
        for (int i = l; i <= r; i++)
        {
            if (a[i] > 0)
                pre[1][a[i]]++;
            if (a[i] < 0)
                pre[0][-a[i]]++;
        }

        for (int i = 0; i <= cnt; i++)
            pre[0][i] += pre[0][i - 1], pre[1][i] += pre[1][i - 1];
        // cout << pre[1][1] << endl;
        for (int i = 0; i < cnt; i++)
        {
            // if (dp[i] == -1e9)
            //     continue;
            ndp[i + 1] = max(ndp[i + 1], dp[i] + pre[1][i + 1] + pre[0][(cnt - (i + 1))]);
            ndp[i] = max(ndp[i], dp[i] + pre[1][i] + pre[0][cnt - i]);
        }
        for (int i = 0; i <= cnt; i++)
            dp[i] = ndp[i];
        l = nxt[l + 1];
    }
    int ans = 0;
    for (int i = 0; i <= cnt; i++)
        ans = max(ans, dp[i]);
    printf("%d\n", ans);
}