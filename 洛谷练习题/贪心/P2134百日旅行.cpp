#include <bits/stdc++.h>
#define int long long
using namespace std;
int n, p, q, ans = 1e18;
signed main()
{
    scanf("%lld%lld%lld", &n, &p, &q);
    for (int i = 0; i <= n; i++)
        ans = min(ans, q * i + ((n - i) % (i + 1)) * ((n - i) / (i + 1) + 1) * p * ((n - i) / (i + 1) + 1) + (i + 1 - ((n - i) % (i + 1))) * ((n - i) / (i + 1)) * p * ((n - i) / (i + 1)));
    return printf("%lld", ans), 0;
}