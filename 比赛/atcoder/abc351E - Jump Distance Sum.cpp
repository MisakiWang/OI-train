#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 2e5 + 5;
int n, cnt1, cnt2, ans;
int d[4][N];

signed main()
{
    scanf("%lld", &n);
    for (int i = 1; i <= n; i++)
    {
        int x, y;
        scanf("%lld%lld", &x, &y);
        if ((x + y) % 2)
            d[0][++cnt1] = x + y, d[1][cnt1] = x - y;
        else
            d[2][++cnt2] = x + y, d[3][cnt2] = x - y;
    }
    for (int k = 0; k < 4; k++)
    {
        if (k < 2)
        {
            sort(d[k] + 1, d[k] + 1 + cnt1);
            for (int i = 1; i <= cnt1; i++)
                ans += d[k][i] * (2 * i - 1 - cnt1);
        }
        else
        {
            sort(d[k] + 1, d[k] + 1 + cnt2);
            for (int i = 1; i <= cnt2; i++)
                ans += d[k][i] * (2 * i - 1 - cnt2);
        }
    }
    printf("%lld", ans / 2);
    return 0;
}
// 0 0 - 0 0
// 1 0 - 1 1
// 0 1 - 1 -1
// 1 1 - 2 0