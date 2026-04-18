#include <bits/stdc++.h>
using namespace std;

long long T, n, d, e, p, q;

int main()
{
    scanf("%lld", &T);
    while (T--)
    {
        scanf("%lld%lld%lld", &n, &e, &d);
        long long cnt = n - e * d + 2;
        long long l = 1, r = cnt / 2;
        while (l <= r)
        {
            long long mid = (l + r) >> 1;
            if (mid * (cnt - mid) < n)
                l = mid + 1;
            else
                r = mid - 1;
        }
        if (n % l == 0 && l + n / l == cnt)
            printf("%lld %lld\n", l, n / l);
        else
            printf("NO\n");
    }
    return 0;
}