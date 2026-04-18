#include <bits/stdc++.h>
#define int long long
using namespace std;

int a, b, c, d, j, ans;

signed main()
{
    scanf("%lld%lld%lld%lld", &a, &b, &c, &d);
    a--, c--;
    if (b > d)
        swap(a, c), swap(b, d);
    if (d / b > c / b)
        ans = b;
    else
        for (int i = 1; i <= b; i = j + 1)
        {
            j = b / (b / i), j = min(j, d / (d / i));
            if (j < a)
                j = min(j, a / (a / j));
            if (j < c)
                j = min(j, c / (c / j));
            if (a / j < b / j && c / j < d / j)
                ans = j;
        }
    return printf("%lld", ans), 0;
}