#include <bits/stdc++.h>
using namespace std;

int n, a, ans;

int gcd(int x, int y)
{
    while (y)
    {
        int c = x;
        x = y, y = c % y;
    }
    return x;
}

int main()
{
    scanf("%d", &n);
    for (int i = 1; i <= n; i++)
    {
        scanf("%d", &a);
        a = a < 0 ? -a : a;
        if (i == 1)
            ans = a;
        else
            ans = gcd(ans, a);
    }
    return printf("%d", ans), 0;
}