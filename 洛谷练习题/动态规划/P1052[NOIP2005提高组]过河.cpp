#include <bits/stdc++.h>
using namespace std;

int l, s, t, m, a[101], f[3000001], stone[3000001], ans = 1e9;

int main()
{
    scanf("%d%d%d%d", &l, &s, &t, &m);
    for (int i = 1; i <= m; i++)
        scanf("%d", &a[i]);
    sort(a + 1, a + 1 + m);
    for (int i = 2; i <= m; i++)
    {
        a[i] = a[i - 1] + (a[i] - a[i - 1]) % 2520;
        stone[a[i]] = 1;
    }
    memset(f, 0x3f, sizeof(f));
    f[0] = 0;
    l = a[m];
    for (int i = t; i <= l + t; i++)
        for (int j = s; j <= t; j++)
        {
            f[i] = min(f[i], f[i - j]);
            f[i] += stone[i];
        }
    for (int i = l; i <= l + t; i++)
        ans = min(ans, f[i]);
    printf("%d", ans);
    return 0;
}