#include <bits/stdc++.h>
using namespace std;

int n, m, t, p, f[51][501], maxn[51], g[51], cnt, tot, ans[51][501][51], asn = -1;
map<string, int> mp;
string S;
struct sub
{
    int sc, tm;
} s[50][15001];

void dp(int o)
{
    for (int i = 1; i <= g[o]; i++)
        for (int j = t; j >= s[o][i].tm; j--)
            f[o][j] = max(f[o][j], f[o][j - s[o][i].tm] + s[o][i].sc), f[o][j] = min(f[o][j], 100);
}

int main()
{
    scanf("%d", &n);
    for (int i = 1; i <= n; i++)
        cin >> S, mp[S] = i;
    cnt = n;
    scanf("%d", &m);
    for (int i = 1, x, y; i <= m; i++)
    {
        cin >> S;
        scanf("%d%d", &x, &y);
        int k = mp[S];
        g[k]++;
        s[k][g[k]].sc = x, s[k][g[k]].tm = y;
        maxn[k] += s[k][g[k]].tm;
    }
    scanf("%d%d", &t, &p);
    tot = t;
    for (int i = 1; i <= n; i++)
    {
        dp(i);
        if (cnt > p)
            for (int j = 0; j <= 500; j++)
            {
                if (f[i][j] >= 60)
                {
                    tot -= j;
                    cnt--;
                    break;
                }
            }
    }
    if (cnt > p || cnt < 0)
        return printf("-1"), 0;
    memset(ans, -0x3f, sizeof(ans));
    ans[0][0][0] = 0;
    for (int i = 1; i <= n; i++)
        for (int k = t; k >= 0; k--)
            for (int l = k; l >= 0; l--)
                for (int j = 0; j <= p; j++)
                    if (f[i][l] >= 60)
                        ans[i][k][j] = max(ans[i][k][j], ans[i - 1][k - l][j] + f[i][l]);
                    else if (j)
                        ans[i][k][j] = max(ans[i][k][j], ans[i - 1][k - l][j - 1] + f[i][l]);
    for (int i = 0; i <= t; i++)
        for (int j = 0; j <= p; j++)
            asn = max(asn, ans[n][i][j]);
    printf("%d", asn);
    return 0;
}