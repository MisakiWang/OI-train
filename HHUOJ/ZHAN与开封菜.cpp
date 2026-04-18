#include <bits/stdc++.h>
using namespace std;

const int N = 1001;
int n, a, b, c, w[N], p[N], d[N], f[N][N], ans;

int main()
{
    memset(f, -1, sizeof(f));
    scanf("%d%d%d%d", &n, &a, &b, &c);
    for (int i = 1; i <= n; i++)
        scanf("%d%d%d", &w[i], &d[i], &p[i]);
    f[0][0] = 0;
    for (int i = 1; i <= n; i++)
    {
        for (int j = w[i]; j <= b; j++)
        {
            for (int g = p[i]; g <= c; g++)
            {
                if (f[j - w[i]][g - p[i]] != -1)
                    f[j][g] = max(f[j][g], f[j - w[i]][g - p[i]] + d[i]);
            }
        }
    }
    bool fg = 0;
    int ans = f[b][c];
    for (int i = b; i >= a; i--)
        for (int j = 0; j <= c; j++)
            if (f[i][j] != -1)
            {
                fg = 1;
                ans = max(ans, f[i][j]);
            }
    if (fg)
        printf("%d", ans);
    else
        printf("-1");
    return 0;
}
// 2 7 7 4 5 7 2 3 3 1