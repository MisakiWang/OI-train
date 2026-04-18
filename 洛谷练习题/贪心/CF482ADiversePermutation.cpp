#include <bits/stdc++.h>
using namespace std;

long long n, k, l, r;

int main()
{
    scanf("%lld%lld", &n, &k);
    l = 1, r = l + k;
    while (l <= r)
    {
        if (l == r)
            printf("%lld ", l);
        else
            printf("%lld %lld ", l, r);
        l++, r--;
    }
    for (int i = 2 + k; i <= n; i++)
        printf("%d ", i);
    return 0;
}