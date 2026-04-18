#include <bits/stdc++.h>
using namespace std;

long long n, a[100001], d[100001], x, y;

int main()
{
    scanf("%lld", &n);
    for (int i = 1; i <= n; i++)
        scanf("%lld", &a[i]), d[i] = a[i] - a[i - 1];
    for (int i = 2; i <= n; i++)
        if (d[i] > 0)
            x += d[i];
        else
            y -= d[i];
    printf("%lld\n%lld", max(x, y), abs(x - y) + 1);
    return 0;
}
