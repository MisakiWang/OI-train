#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 2e6 + 6;
const int mod = 19930726;
int n, k, r, mid, ans = 1, num, t[N], cnt[N], o;
char p[N];

int ksm(int x, int y)
{
    if (x == 1)
        return 1;
    int ans = 1, a = x;
    while (y)
    {
        if (y & 1)
            ans = ans * a % mod;
        a = a * a % mod;
        y >>= 1;
    }
    return ans;
}

signed main()
{
    scanf("%lld%lld", &n, &k);
    p[0] = '!';
    for (int i = 1; i <= n; i++)
    {
        char a;
        cin >> a;
        p[++num] = '#', p[++num] = a;
    }
    p[++num] = '#';
    for (int i = 1; i <= num; i++)
    {
        if (mid < r)
            t[i] = min(t[(mid << 1) - i], r - i + 1);
        while (p[i - t[i]] == p[i + t[i]])
            t[i]++;
        if (i + t[i] > r)
            r = i + t[i] - 1, mid = i;
        if ((t[i] - 1) % 2)
            cnt[t[i] - 1]++;
    }
    for (int i = n; i >= 1; i--)
    {
        if (i % 2 == 0)
            continue;
        o += cnt[i];
        if (o <= k)
            ans = ans * ksm(i, o) % mod, k -= o;
        else
        {
            ans = ans * ksm(i, k) % mod;
            break;
        }
    }
    printf("%lld", ans);
    return 0;
}