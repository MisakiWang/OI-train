#include <bits/stdc++.h>
using namespace std;

int n, f[200001];
struct dian
{
    double x, y;
} d[200001];
bool cmp1(const dian &x, const dian &y)
{
    if (x.x == y.x)
        return x.y < y.y;
    else
        return x.x < y.x;
}
bool cmp2(const int &a, const int &b) { return d[a].y < d[b].y; }
double ji(int i, int j) { return sqrt((d[i].x - d[j].x) * (d[i].x - d[j].x) + (d[i].y - d[j].y) * (d[i].y - d[j].y)); }
double minn(int l, int r)
{
    double dis = 1e9;
    if (l == r)
        return dis;
    if (l + 1 == r)
        return ji(l, r);
    int mid = (l + r) >> 1;
    double di1 = minn(l, mid);
    double di2 = minn(mid + 1, r);
    dis = min(di1, di2);
    int num = 0;
    for (int i = l; i <= r; i++)
        if (fabs(d[i].x - d[mid].x) <= dis)
            f[++num] = i;
    sort(f + 1, f + num + 1, cmp2);
    for (int i = 1; i <= num; i++)
        for (int j = i + 1; j <= num && d[f[j]].y - d[f[i]].y < dis; j++)
            dis = min(dis, ji(f[i], f[j]));
    return dis;
}

int main()
{
    scanf("%d", &n);
    for (int i = 1; i <= n; i++)
        scanf("%lf%lf", &d[i].x, &d[i].y);
    sort(d + 1, d + n + 1, cmp1);
    printf("%.4lf", minn(1, n));
    return 0;
}