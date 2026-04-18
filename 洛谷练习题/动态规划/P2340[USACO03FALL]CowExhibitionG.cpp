#include <bits/stdc++.h>
using namespace std;

int n, a[401], b[401], f[800005], ans = -1e9;

int main()
{
    scanf("%d", &n);
    for (int i = 1; i <= n; i++)
        scanf("%d%d", &a[i], &b[i]);
    memset(f, -0x3f, sizeof(f));
    f[400000] = 0;
    for (int i = 1; i <= n; i++)
    {
        if (a[i] >= 0)
            for (int j = 800000; j >= a[i]; j--)
                f[j] = max(f[j], f[j - a[i]] + b[i]);
        else
            for (int j = 0; j <= 800000 + a[i]; j++)
                f[j] = max(f[j], f[j - a[i]] + b[i]);
    }
    for (int i = 400000; i <= 800000; i++)
        if (f[i] >= 0)
            ans = max(ans, f[i] + i - 400000);
    printf("%d", ans);
    return 0;
}