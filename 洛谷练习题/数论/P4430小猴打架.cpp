#include <bits/stdc++.h>
using namespace std;

const int mod = 9999991;
long long n, ans = 1;

int main()
{
    scanf("%lld", &n);
    for (int i = 1; i <= n - 2; i++)
        ans = ans * n % mod;
    for (int i = 1; i <= n - 1; i++)
        ans = ans * i % mod;
    return printf("%lld", ans), 0;
}