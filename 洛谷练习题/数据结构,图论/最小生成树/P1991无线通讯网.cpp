#include <bits/stdc++.h>
using namespace std;
int f[1001], num, tot;
struct dian
{
    double x, y;
} d[1001];
struct bian
{
    int u, v;
    double w;
} b[1000001];
int find(int x)
{
    if (f[x] != x)
        f[x] = find(f[x]);
    return f[x];
}
double juli(int x, int y)
{
    return (double)(sqrt((double)(d[x].x - d[y].x) * (d[x].x - d[y].x) + (double)(d[x].y - d[y].y) * (d[x].y - d[y].y)));
}
bool cmp(bian x, bian y) { return x.w < y.w; }
int main()
{
    int n, m;
    double k = 0.0;
    cin >> m >> n;
    for (int i = 1; i <= n; i++)
        f[i] = i;
    for (int i = 1; i <= n; i++)
        cin >> d[i].x >> d[i].y;
    for (int i = 1; i <= n; i++)
        for (int j = i + 1; j <= n; j++)
            if (i != j)
            {
                b[++tot].w = juli(i, j);
                b[tot].u = i;
                b[tot].v = j;
            }
    sort(b + 1, b + 1 + tot, cmp);
    for (int i = 1; i <= tot; i++)
    {
        int xx = find(b[i].u), yy = find(b[i].v);
        if (xx != yy)
        {
            f[xx] = yy;
            num++;
            k = b[i].w;
        }
        if (num == n - m)
            break;
    }
    printf("%0.2f", k);
    return 0;
}