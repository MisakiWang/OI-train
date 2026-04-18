#pragma GCC optimize(2)
#include <bits/stdc++.h>
#define eps 1e-10
#define re register
#define N 5001001
#define MAX 2001
#define PI acos(-1)
using namespace std;
typedef long long ll;
typedef double db;
inline void read(re ll &ret)
{
    ret = 0;
    re ll pd = 0;
    re char c = getchar();
    while (!isdigit(c))
    {
        pd |= c == '-';
        c = getchar();
    }
    while (isdigit(c))
    {
        ret = (ret << 1) + (ret << 3) + (c ^ 48);
        c = getchar();
    }
    ret = pd ? -ret : ret;
}
ll n, a[N], k, all, nxt[N];
bool vis[N];
inline bool dfs(re ll deep, re ll now, re ll las)
{
    bool flag = false;
    now %= k;

    if (!now)
    {
        if (deep > n)
            return true;
        for (re int i = 1; i <= n; i++)
        {
            if (!vis[i])
            {
                vis[i] = true;
                flag += dfs(deep + 1, now + a[i], i);
                vis[i] = false;
                if (flag)
                    return true;
                return false;
            }
        }
    }
    re ll l = las + 1, r = n, mid, tmp;
    while (l < r)
    {
        mid = l + r >> 1;
        if (a[mid] + now <= k)
            r = mid, tmp = mid;
        else
            l = mid + 1;
    }
    for (re int i = l; i <= n; i++)
    {
        if (vis[i])
            continue;
        vis[i] = true;
        flag += dfs(deep + 1, now + a[i], i);
        vis[i] = false;
        if (flag)
            return true;
        if (a[i] + now == k || !now)
            return false;
        i = nxt[i];
    }
    return false;
}
inline bool cmp(re ll x, re ll y)
{
    return x > y;
}
int main()
{
    all = 0;
    read(n);
    if (!n)
        exit(0);
    for (re int i = 1; i <= n; i++)
    {
        read(a[i]);
        if (a[i] > 50)
            a[i] = 0;
        all += a[i];
    }
    sort(a + 1, a + n + 1, cmp);

    for (re int i = 1; i <= n; i++)
    {
        if (a[i] && !a[i + 1])
        {
            n = i;
            break;
        }
    }
    //	cout<<n<<endl;
    nxt[n] = n;
    for (re int i = n - 1; i; i--)
    {
        if (a[i] == a[i + 1])
            nxt[i] = nxt[i + 1];
        else
            nxt[i] = i;
    }
    for (k = a[1]; k <= all / 2; k++)
    {
        if (all % k)
            continue;
        vis[1] = true;
        if (dfs(2, a[1], 1))
        {
            vis[1] = false;
            printf("%lld\n", k);
            main();
        }
    }
    printf("%lld\n", all);
    main();
    exit(0);
}