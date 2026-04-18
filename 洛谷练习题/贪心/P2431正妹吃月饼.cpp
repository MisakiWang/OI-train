#include <bits/stdc++.h>
#define int long long
using namespace std;

int ans, l, r;

signed main()
{

    scanf("%lld%lld", &l, &r);
    while ((l | (l + 1)) <= r)
        l |= l + 1;
    while (l)
        ans += l & 1, l >>= 1;
    printf("%lld", ans);
    return 0;
}