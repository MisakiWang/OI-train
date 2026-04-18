#include <bits/stdc++.h>
using namespace std;

long long n, sum;

int main()
{
    scanf("%lld", &n);
    for (int i = 1; i <= sqrt(n); i++)
    {
        if (n % i == 0)
            sum += i, sum = sum + n / i;
        if (i * i == n)
            sum -= i;
    }
    printf("%lld", sum);
}