#include <bits/stdc++.h>
using namespace std;

int n, k, sum[101];
double f[101];
struct month
{
    int income;
    double r;
} m[101];

int main()
{
    scanf("%d%d", &n, &k);
    for (int i = 1; i <= n; i++)
        scanf("%d%lf", &m[i].income, &m[i].r), sum[i] = sum[i - 1] + m[i].income;
    for (int i = 1; i <= n; i++)
    {
        for (int j = 0; j < i; j++)
            f[i] = max(f[i], f[j] + (sum[i] - sum[j]) / m[i].r);
    }
    for (int i = 1; i <= n; i++)
        if (f[i] >= (double)k)
        {
            printf("%d", i);
            return 0;
        }
    printf("Poor Novitch!");
    return 0;
}