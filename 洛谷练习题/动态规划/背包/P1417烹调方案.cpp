#include <bits/stdc++.h>
using namespace std;

long long t, n, dp[100001], ans;
struct food
{
    long long a, b, c;
} f[51];

bool cmp(food x, food y) { return x.c * y.b < y.c * x.b; }

int main()
{
    scanf("%lld%lld", &t, &n);
    for (int i = 1; i <= n; i++)
        scanf("%lld", &f[i].a);
    for (int i = 1; i <= n; i++)
        scanf("%lld", &f[i].b);
    for (int i = 1; i <= n; i++)
        scanf("%lld", &f[i].c);
    sort(f + 1, f + 1 + n, cmp);
    for (int i = 1; i <= n; i++)
        for (int j = t; j >= f[i].c; j--)
            dp[j] = max(dp[j], dp[j - f[i].c] + f[i].a - j * f[i].b);
    for (int i = 1; i <= t; i++)
        ans = max(ans, dp[i]);
    printf("%lld", ans);
    return 0;
}