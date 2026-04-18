#include <bits/stdc++.h>
#define int long long
using namespace std;

int T, n, x;

int find(int a, int b)
{
    int l = 1, r = x - a - b, mid, ans;
    while (l <= r)
    {
        mid = (l + r) >> 1;
        if (a + b + mid <= x && a * b + b * mid + a * mid <= n)
        {
            ans = mid;
            l = mid + 1;
        }
        else
            r = mid - 1;
    }
    return ans;
}

void solve()
{
    scanf("%lld%lld", &n, &x);
    int ans = 0;
    for (int a = 1; a <= n; a++)
    {
        for (int b = 1; b <= n; b++)
        {
            if (a * b + a + b > n || a + b + 1 > x)
                break;
            // cout << a << " " << b << endl;
            int c = find(a, b);
            //cout << a << " " << b << " " << c << endl;
            ans += c;
        }
    }
    printf("%lld\n", ans);
}

signed main()
{
    scanf("%lld", &T);
    while (T--)
        solve();
}