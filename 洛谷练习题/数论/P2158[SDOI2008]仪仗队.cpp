#include <bits/stdc++.h>
using namespace std;

int n;
long long ans, f[40001];

int main()
{
    scanf("%d", &n);
    if (n == 1)
        return printf("0"), 0;
    n--;
    ans = n * n;
    for (int i = n; i >= 2; i--)
    {
        f[i] = (n / i) * (n / i);
        for (int j = 2 * i; j <= n; j += i)
            f[i] -= f[j];
        ans -= f[i];
    }
    return printf("%lld", ans + 2), 0;
}