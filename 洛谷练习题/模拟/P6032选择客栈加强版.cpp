#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 2e6 + 6;
int n, k, p, aft[N], cnt[N], ans, pre, tot[N];

signed main()
{
    cin >> n >> k >> p;
    for (int i = 1, c, pr; i <= n; i++)
    {
        cin >> c >> pr;
        if (pr <= p)
            pre = i;
        if (pre >= aft[c])
            tot[c] = cnt[c];
        aft[c] = i;
        ans += tot[c];
        cnt[c]++;
    }
    cout << ans;
}