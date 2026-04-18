#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 2e6 + 6;
int pr[N], ph[N], T, tot, fz[N], t, maxn, y, ans, u[11], v[11];
bool rt[N], p[N], q[N], num[N];

void su(int n)
{
    rt[2] = rt[4] = ph[1] = 1;
    for (int i = 2; i <= n; i++)
    {
        if (!num[i])
            ph[i] = i - 1, pr[++tot] = i;
        for (int j = 1; pr[j] * i <= n && j <= tot; j++)
        {
            num[pr[j] * i] = 1;
            if (i % pr[j] == 0)
            {
                ph[pr[j] * i] = ph[i] * pr[j];
                break;
            }
            ph[pr[j] * i] = ph[i] * ph[pr[j]];
        }
    }
    for (int i = 2; i <= tot; i++)
    {
        for (int j = 1; j * pr[i] <= n; rt[j *= pr[i]] = 1)
            ;
        for (int j = 2; j * pr[i] <= n; rt[j *= pr[i]] = 1)
            ;
    }
}

int fpow(int x, int y, int p)
{
    int res = 1;
    while (y)
    {
        if (y & 1)
            res = res * x % p;
        y >>= 1;
        x = x * x % p;
    }
    return (res % p + p) % p;
}

signed main()
{
    scanf("%lld", &T);
    for (int i = 1; i <= T; i++)
        scanf("%lld%lld", &u[i], &v[i]), maxn = max(maxn, u[i]);
    su(maxn);
    for (int o = 1; o <= T; o++)
    {
        t = 0, ans = 0;
        int n = u[o], d = v[o];
        if (!rt[n])
        {
            printf("0\n\n");
            continue;
        }
        int res = ph[n];
        for (int i = 1; pr[i] * pr[i] <= res; i++)
        {
            if (res % pr[i] == 0)
            {
                fz[++t] = pr[i];
                while (res % pr[i] == 0)
                    res /= pr[i];
                for (int j = pr[i]; j <= ph[n]; j += pr[i])
                    p[j] = 1;
            }
        }
        if (res > 1)
        {
            fz[++t] = res;
            for (int j = res; j <= ph[n]; j += res)
                p[j] = 1;
        }
        for (int i = 1;; i++)
        {
            int k;
            while (fpow(i, ph[n], n) != 1)
                i++;
            for (k = 1; k <= t && fpow(i, ph[n] / fz[k], n) != 1; k++)
                ;
            if (k > t)
            {
                y = i;
                break;
            }
        }
        for (int i = 1, k = y; i <= ph[n]; i++)
        {
            if (!p[i])
                q[y] = 1, ans++;
            else
                p[i] = 0;
            y = k * y % n;
        }
        printf("%lld\n", ans);
        for (int i = 1, k = 0; i < n; i++)
        {
            if (q[i])
            {
                q[i] = 0, k++;
                if (k == d)
                    k = 0, printf("%lld ", i);
            }
        }
        printf("\n");
    }
    return 0;
}