#include <bits/stdc++.h>
#define int long long
using namespace std;

const int p = 1e9 + 9;
int T, n;

int fpow(int x, int y)
{
    int res = 1;
    while (y)
    {
        if (y & 1)
            res = res * x % p;
        x = x * x % p;
        y >>= 1;
    }
    return (res % p + p) % p;
}

signed main()
{
    scanf("%lld", &T);
    while (T--)
    {
        scanf("%lld", &n);
        printf("%lld\n", fpow(n, n - 1));
    }
    return 0;
}