#include <bits/stdc++.h>
using namespace std;

int T, n, k, pre[1001][1001], a[1001][1001];

void solve()
{
    scanf("%d%d", &n, &k);
    memset(pre, 0, sizeof(pre));
    memset(a, 0, sizeof(a));
    for (int i = 1; i <= n; i++)
    {
        string s;
        cin >> s;
        for (int j = 0; j < n; j++)
            a[i][j + 1] = s[j] - '0';
    }

    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            pre[i][j] = pre[i - 1][j] + pre[i][j - 1] - pre[i - 1][j - 1] + a[i][j];
    int cnt = k;
    for (int i = cnt; i <= n; i += cnt)
    {
        for (int j = cnt; j <= n; j += cnt)
        {
            if (pre[i][j] - pre[i - cnt][j] - pre[i][j - cnt] + pre[i - cnt][j - cnt] == cnt * cnt)
                printf("1");
            if (pre[i][j] - pre[i - cnt][j] - pre[i][j - cnt] + pre[i - cnt][j - cnt] == 0)
                printf("0");
        }
        printf("\n");
    }
}

int main()
{
    scanf("%d", &T);
    while (T--)
        solve();
}