#include <bits/stdc++.h>
using namespace std;
int f[10001], n, k, num, tot, x[1001], y[1001];
int find(int x)
{
    if (f[x] != x)
        return f[x] = find(f[x]);
}
struct bian
{
    int u, v;
    double w;
} b[1000000];
double juli(int a, int b) { return (double)(sqrt((double)(x[a] - x[b]) * (x[a] - x[b]) + (double)(y[a] - y[b]) * (y[a] - y[b]))); }
bool cmp(bian x, bian y) { return x.w < y.w; }
int main()
{
    scanf("%d%d", &n, &k);
    for (int i = 1; i <= n; i++)
        f[i] = i;
    for (int i = 1; i <= n; i++)
        scanf("%d%d", &x[i], &y[i]);
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
        {
            if (i != j)
            {
                double w = juli(i, j);
                b[++num].u = i;
                b[num].v = j;
                b[num].w = w;
            }
        }
    double ans;
    sort(b + 1, b + 1 + num, cmp);
    for (int i = 1; i <= num; i++)
    {
        int xx = find(b[i].u), yy = find(b[i].v);
        if (xx != yy)
        {
            f[xx] = yy;
            tot++;
            ans = b[i].w;
            if (tot == n - k + 1)
                break;
        }
    }
    printf("%.2f", ans);
    return 0;
}