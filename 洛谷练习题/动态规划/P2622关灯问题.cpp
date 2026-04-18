#include <bits/stdc++.h>
using namespace std;
int a[101][11];
int f[1 << 11];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= n; j++)
            cin >> a[i][j];
    memset(f, 0x3f, sizeof f);
    f[(1 << n) - 1] = 0;
    for (int i = (1 << n) - 1; i >= 0; i--)
    {
        for (int j = 1; j <= m; j++)
        {
            int k = i;
            for (int g = 1; g <= n; g++)
            {
                if (a[j][g] == 0)
                    continue;
                if (a[j][g] == 1 && (k & (1 << (g - 1))))
                    k ^= (1 << (g - 1));
                if (a[j][g] == -1 && !(k & (1 << (g - 1))))
                    k ^= (1 << (g - 1));
            }
            f[k] = min(f[k], f[i] + 1);
        }
    }
    if (f[0] >= 1e8)
        cout << -1;
    else
        cout << f[0];
    return 0;
}