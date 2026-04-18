#include <bits/stdc++.h>
using namespace std;

long long a, b, ans = 1;

int main()
{
    scanf("%lld%lld", &a, &b);
    for (int i = 1; i <= b; i++)
    {
        ans *= a;
        if (ans > 1e9)
        {
            printf("-1\n");
            return 0;
        }
    }
    printf("%lld", ans);
    return 0;
}