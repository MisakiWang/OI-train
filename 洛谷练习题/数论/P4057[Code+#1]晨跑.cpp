#include <bits/stdc++.h>
using namespace std;

long long a, b, c;

int main()
{
    scanf("%lld%lld%lld", &a, &b, &c);
    long long x = b * c / __gcd(b, c);
    printf("%lld", a * x / __gcd(a, x));
    return 0;
}