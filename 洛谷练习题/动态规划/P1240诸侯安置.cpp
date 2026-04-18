#include <bits/stdc++.h>
using namespace std;
const int mod = 504;
int f[210][210], l[210], ans;
int main()
{
    int n, k;
    scanf("%d%d", &n, &k);
    if (k > 2 * n - 1)
    {
        cout << 0;
        return 0;
    }
    for (int i = 1; i <= n; i++)
        l[2 * i - 1] = l[2 * i] = 2 * i - 1;
    f[0][0] = 1;
    for (int i = 1; i <= 2 * n - 1; i++)
        for (int j = 1; j <= i; j++)
            for (int g = j - 1; g < i; g++)
                f[i][j] = (f[i][j] + f[g][j - 1] * (l[i] - j + 1)) % mod;
    for (int i = k; i <= n * 2 - 1; i++)
        ans = (ans + f[i][k]) % mod;
    printf("%d", ans % mod);
    return 0;
}