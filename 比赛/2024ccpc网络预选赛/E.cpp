#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 2e5 + 5;
const int p = 998244353;
int n, m, ans, x, sum;

int ksm(int a, int b)
{
    int ans = 1;
    while (b)
    {
        if (b & 1)
            ans = (ans * a) % p;
        a = (a * a) % p;
        b >>= 1;
    }
    return ans % p;
}

signed main()
{
    scanf("%lld%lld", &n, &m);
    bool f = 0;
    for (int i = 0; i <= m; i++)
    {
        if (!f && pow(26, i) < n)
        {
            int cnt = pow(26, i);
            ans = (ans + cnt) % p;
        }
        else
            ans = (ans + n) % p, f = 1;
    }
    for (int i = 0; i <= m; i++)
    {
        int x = ksm(26, p - 2) % p;
        x = (x + p) % p;
        int cnt = ksm(((1 - ksm(x, i)) % p + p) % p, n);
        sum = (sum + ((1 - cnt) % p + p) % p * ksm(26, i) % p) % p;
    }
    printf("%lld %lld", ans, sum);
}