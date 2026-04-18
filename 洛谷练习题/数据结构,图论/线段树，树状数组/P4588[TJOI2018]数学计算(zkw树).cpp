#include <bits/stdc++.h>
#define int long long
using namespace std;

int tre[4000009], t, n, m, mod, p;

signed main()
{
    scanf("%lld", &t);
    while (t--)
    {
        scanf("%lld%lld", &n, &mod);
        for (m = 1; m <= n; m <<= 1)
            ;
        fill(tre + 1, tre + m + n + 2, 1);
        for (int i = 1, a = 0, b = 0; i <= n; i++)
        {
            scanf("%lld%lld", &a, &b);
            a == 1 ? tre[p = i + m] = b % mod : tre[p = b + m] = 1;
            while (p >>= 1)
                tre[p] = tre[p << 1] * tre[p << 1 | 1] % mod;
            printf("%lld\n", tre[1]);
        }
    }
    return 0;
}