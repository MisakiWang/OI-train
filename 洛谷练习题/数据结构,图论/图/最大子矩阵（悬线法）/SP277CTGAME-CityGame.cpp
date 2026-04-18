#include <bits/stdc++.h>
using namespace std;

const int N = 1001;
int T, n, m, l[N][N], r[N][N], up[N][N], ans, mp[N][N];
char a;

int main()
{
    scanf("%d", &T);
    while (T--)
    {
        memset(l, 0, sizeof(l));
        memset(r, 0, sizeof(r));
        memset(mp, 0, sizeof(mp));
        memset(up, 0, sizeof(up));
        ans = 0;
        scanf("%d%d", &n, &m);
        for (int i = 1; i <= n; i++)
            for (int j = 1; j <= m; j++)
            {
                cin >> a;
                if (a == 'F')
                {
                    mp[i][j] = 1;
                    l[i][j] = r[i][j] = j;
                    up[i][j] = 1;
                }
            }
        for (int i = 1; i <= n; i++)
        {
            for (int j = 2; j <= m; j++)
                if (mp[i][j] && mp[i][j - 1])
                    l[i][j] = l[i][j - 1];
            for (int j = m - 1; j >= 1; j--)
                if (mp[i][j] && mp[i][j + 1])
                    r[i][j] = r[i][j + 1];
        }
        for (int i = 2; i <= n; i++)
            for (int j = 1; j <= m; j++)
            {
                if (mp[i][j] && mp[i - 1][j])
                {
                    up[i][j] = up[i - 1][j] + 1;
                    l[i][j] = max(l[i][j], l[i - 1][j]);
                    r[i][j] = min(r[i][j], r[i - 1][j]);
                }
                ans = max(ans, up[i][j] * (r[i][j] - l[i][j] + 1));
            }
        printf("%d\n", ans * 3);
        puts("");
    }
    return 0;
}