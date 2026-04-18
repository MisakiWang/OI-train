#include <bits/stdc++.h>
using namespace std;
const int p = 9;
int piz[200001], n, m, t, d, f[100001], tot[1 << p], v[200001], firstans, seans, belong[1 << p], v1 = 1e9 + 5, v2 = 1e9 + 5;
bool ap[1 << p];
int main()
{
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i++)
    {
        scanf("%d", &t);
        for (int j = 1; j <= t; j++)
        {
            scanf("%d", &d);
            d--;
            f[i] += (1 << d);
        }
    }
    for (int i = 1; i <= m; i++)
    {
        scanf("%d%d", &v[i], &t);
        if (v[i] < v2)
        {
            if (v[i] < v1)
            {
                v2 = v1;
                seans = firstans;
                v1 = v[i];
                firstans = i;
            }
            else
            {
                seans = i;
                v2 = v[i];
            }
        }
        for (int j = 1; j <= t; j++)
        {
            scanf("%d", &d);
            d--;
            piz[i] += (1 << d);
            if (belong[piz[i]] != 0)
            {
                if (v[belong[piz[i]]] > v[i])
                    belong[piz[i]] = i;
            }
            else
                belong[piz[i]] = i;
            ap[piz[i]] = 1;
        }
    }
    int s = 1 << p, maxn = 0, minn = 2e9 + 5, ans1 = 0, ans2 = 0;
    for (int i = 0; i < s; i++)
        for (int j = 1; j <= n; j++)
            if ((f[j] & i) == f[j])
                tot[i]++;
    for (int i = 0; i < s; i++)
        for (int j = 0; j < s; j++)
        {
            if (ap[i] && ap[j])
            {
                if (tot[i | j] > maxn)
                {
                    maxn = tot[i | j];
                    ans1 = belong[i];
                    ans2 = belong[j];
                    minn = v[belong[i]] + v[belong[j]];
                }
                else if (tot[i | j] == maxn && minn > v[belong[i]] + v[belong[j]])
                {
                    minn = v[belong[i]] + v[belong[j]];
                    ans1 = belong[i];
                    ans2 = belong[j];
                    // cout << ans1 << " " << ans2 << endl;
                }
            }
        }
    if (ans1 == ans2 && ans1 == 0)
        ans1 = firstans, ans2 = seans;
    if (ans1 == ans2)
        ans1 = firstans;
    if (ans1 == ans2)
        ans1 = seans;
    printf("%d %d", ans1, ans2);
    return 0;
}