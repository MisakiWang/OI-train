#include <bits/stdc++.h>
using namespace std;

int d, n, f[10001];
struct laji
{
    int t, s, h;
} l[101];

bool cmp(laji x, laji y) { return x.t < y.t; }

int main()
{
    scanf("%d%d", &d, &n);
    for (int i = 1; i <= n; i++)
        scanf("%d%d%d", &l[i].t, &l[i].s, &l[i].h);
    sort(l + 1, l + 1 + n, cmp);
    f[0] = 10;
    for (int i = 1; i <= n; i++)
        for (int j = d; j >= 0; j--)
        {
            if (f[j] >= l[i].t)
            {
                if (j + l[i].h >= d)
                {
                    printf("%d", l[i].t);
                    return 0;
                }
                f[j + l[i].h] = max(f[j], f[j + l[i].h]);
                f[j] += l[i].s;
            }
        }
    printf("%d", f[0]);
    return 0;
}