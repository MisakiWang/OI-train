#include <bits/stdc++.h>
using namespace std;

int n, k, sum[10001], f[10001], num = 1;
struct Time
{
    int begin, last;
} t[10001];

bool cmp(Time a, Time b) { return a.begin > b.begin; }

int main()
{
    scanf("%d%d", &n, &k);
    for (int i = 1; i <= k; i++)
    {
        scanf("%d%d", &t[i].begin, &t[i].last);
        sum[t[i].begin]++;
    }
    sort(t + 1, t + 1 + k, cmp);
    for (int i = n; i >= 1; i--)
    {
        if (!sum[i])
            f[i] = f[i + 1] + 1;
        else
            for (int j = 1; j <= sum[i]; j++)
            {
                if (f[i + t[num].last] > f[i])
                    f[i] = f[i + t[num].last];
                num++;
            }
    }
    printf("%d", f[1]);
    return 0;
}