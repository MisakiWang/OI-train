#include <bits/stdc++.h>
using namespace std;

const int p = 998244353;
long long sum1, sum2, sum3, ans = 1;
long long a, b, c, x, y;

void exgcd(long long a, long long b, long long &x, long long &y)
{
    if (!b)
    {
        x = 1, y = 0;
        return;
    }
    exgcd(b, a % b, y, x);
    y -= a / b * x;
}

int main()
{
    scanf("%lld%lld%lld", &a, &b, &c);
    exgcd(4, p, x, y);
    x = (x + p) % p;
    // cout << x << endl;
    sum1 = a % p * a % p * (a + 1) % p * (a + 1) % p * x % p;
    x = y = 0;
    exgcd(6, p, x, y);
    x = (x + p) % p;
    // cout << x << endl;
    sum2 = (b + 1) % p * (b % p) % p * ((2 * b + 1) % p) % p * x % p;
    x = y = 0;
    exgcd(2, p, x, y);
    x = (x + p) % p;
    // cout << x << endl;
    sum3 = (c - 1) % p * (c % p) % p * x % p;
    // cout << sum1 << " " << sum2 << " " << sum3 << endl;
    ans = sum1 % p * (sum2 % p) % p * (sum3 % p) % p;
    printf("%lld", ans);
    return 0;
}
