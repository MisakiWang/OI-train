#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 301;
int k, V, n, v[N], w[N], f[5101][60], t[60], ans;

signed main()
{
    scanf("%lld%lld%lld", &k, &V, &n);
    for (int i = 1; i <= n; i++)
        scanf("%lld%lld", &v[i], &w[i]);
    for (int i = 0; i <= 5000; i++)
        for (int j = 0; j <= 50; j++)
            f[i][j] = -1e9;
    f[0][1] = 0;
    for (int i = 1; i <= n; i++)
        for (int j = V; j >= v[i]; j--)
        {
            int a = 1, b = 1, cnt = 0;
            while (cnt <= k)
            {
                if (f[j][a] > f[j - v[i]][b] + w[i])
                    t[++cnt] = f[j][a++];
                else
                    t[++cnt] = f[j - v[i]][b++] + w[i];
            }
            for (int g = 1; g <= k; g++)
                f[j][g] = t[g];
        }
    for (int i = 1; i <= k; i++)
        ans += f[V][i];
    printf("%lld", ans);
    return 0;
}