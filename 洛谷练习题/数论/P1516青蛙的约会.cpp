#include <bits/stdc++.h>
#define int long long
using namespace std;

int x, y, m, n, l;

int exgcd(int a, int b, int &x, int &y)
{
    if (!b)
    {
        x = 1, y = 0;
        return a;
    }
    int gcd = exgcd(b, a % b, y, x);
    y -= a / b * x;
    return gcd;
}

signed main()
{
    scanf("%lld %lld %lld %lld %lld", &x, &y, &m, &n, &l);
    int a = n - m, b = l, xx, yy, s = x - y;
    if (a < 0)
        a = -a, s = -s;
    int gcd = exgcd(a, b, xx, yy);
    if (s % gcd != 0)
        printf("Impossible");
    else
        printf("%lld", (xx * (s / gcd) % (b / gcd) + (b / gcd)) % (b / gcd));
    return 0;
}