#include <bits/stdc++.h>
#define int long long
using namespace std;

int k, x = 1, j = 1;
bool used[1000100];

signed main()
{
    scanf("%lld", &k);
    if (k < 10)
    {
        cout << k << " " << 1;
        return 0;
    }
    while (1)
    {
        x = (x * 10 + 1) % k;
        j++;
        if (used[x])
            return puts("Impossible"), 0;
        used[x] = 1;
        for (int i = 1; i <= 9; i++)
        {
            if (x * i % k == 0)
                return printf("%lld %lld", i, j), 0;
        }
    }
    return 0;
}