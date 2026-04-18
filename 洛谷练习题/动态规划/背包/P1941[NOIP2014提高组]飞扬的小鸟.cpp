#include <bits/stdc++.h>
using namespace std;

const int N = 10011, M = 2010;
int l[N], h[N], f[N][M], x[N], y[N], n, m, k, ans;
bool v[N];

int main()
{
    memset(f, 0x3f, sizeof(f));
    scanf("%d%d%d", &n, &m, &k);
    for (int i = 1; i <= n; i++)
        scanf("%d%d", &x[i], &y[i]), l[i] = 1, h[i] = m;
    for (int i = 1, a, b, c; i <= k; i++)
    {
        scanf("%d%d%d", &a, &b, &c);
        v[a] = 1;
        l[a] = b + 1;
        h[a] = c - 1;
    }
    for (int i = 1; i <= m; i++)
        f[0][i] = 0;
    for (int i = 1; i <= n; i++)
    {
        for (int j = x[i] + 1; j <= m + x[i]; j++)
            f[i][j] = min(f[i][j - x[i]] + 1, f[i - 1][j - x[i]] + 1);
        for (int j = m + 1; j <= m + x[i]; j++)
            f[i][m] = min(f[i][j], f[i][m]);
        for (int j = 1; j <= m - y[i]; j++)
            f[i][j] = min(f[i][j], f[i - 1][j + y[i]]);
        for (int j = 1; j < l[i]; j++)
            f[i][j] = f[0][0];
        for (int j = h[i] + 1; j <= m; j++)
            f[i][j] = f[0][0];
    }
    ans = f[0][0];
    for (int i = 1; i <= m; i++)
        ans = min(ans, f[n][i]);
    if (ans < f[0][0])
        printf("1\n%d", ans);
    else
    {
        int i, j;
        for (i = n; i >= 1; i--)
        {
            for (j = 1; j <= m; j++)
                if (f[i][j] < f[0][0])
                    break;
            if (j <= m)
                break;
        }
        ans = 0;
        for (int j = 1; j <= i; j++)
            if (v[j])
                ans++;
        printf("0\n%d", ans);
    }
    return 0;
}