#include <bits/stdc++.h>
#define int long long
using namespace std;

int x, y, z;

void exgcd(int a, int b)
{
    int t;
    if (b == 0)
    {
        x = 1, y = 0, z = a;
        return;
    }
    exgcd(b, a % b);
    t = x, x = y, y = t - a / b * y;
}

signed main()
{
    int a, b, c;
    scanf("%lld%lld%lld", &a, &b, &c);
    exgcd(a, b);
    c = -c;
    if (c % z)
    {
        printf("-1");
        return 0;
    }
    printf("%lld %lld", c / z * x, c / z * y);
    return 0;
}