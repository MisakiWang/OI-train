#include <bits/stdc++.h>
using namespace std;

const int N = 20, inf = 1e9;
int n, ans, f[N], a[N], maxn;
string s;

int dfs(int x, int v1, int v2)
{
    if (x > n)
        return 0;
    int ret = 0, v = a[x];
    for (int i = 1; i <= n; i++)
    {
        int tmp = 0;
        if (i > 1 && v1 & f[n - i + 1])
            tmp++;
        if (i < n && v1 & f[n - i - 1])
            tmp++;
        if (x > 2 && v2 & f[n - i])
            tmp++;
        if (tmp % 2 == 0 && a[x] & f[n - i])
            return inf;
        if (tmp % 2 && (a[x] & f[n - i]) == 0)
            ret++, v |= f[n - i];
    }
    ret += dfs(x + 1, v, v1);
    return ret >= inf ? inf : ret;
}

int main()
{
    scanf("%d", &n);
    f[0] = 1;
    ans = inf, maxn = 1 << n;
    for (int i = 1; i < N; i++)
        f[i] = f[i - 1] << 1;
    for (int i = 1; i <= n; i++)
    {
        cin >> s;
        for (int j = 1; j <= n; j++)
            if (s[j - 1] - '0')
                a[i] |= f[n - j];
    }
    for (int i = 0; i < maxn; i++)
        if ((i & a[1]) >= a[1])
        {
            int v = dfs(2, a[1] | i, 0), tmp = a[1] ^ i;
            while (tmp)
                v += tmp & 1, tmp >>= 1;
            ans = min(ans, v);
        }
    return printf("%d", ans == inf ? -1 : ans), 0;
}