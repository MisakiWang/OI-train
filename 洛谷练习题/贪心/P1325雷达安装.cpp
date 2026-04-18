#include <bits/stdc++.h>
using namespace std;

int n, d, x, y;

struct node
{
    double l, r;
} dis[1001];

bool cmp(node z, node y) { return z.r < y.r; }

int main()
{
    scanf("%d%d", &n, &d);
    for (int i = 1; i <= n; i++)
    {
        scanf("%d%d", &x, &y);
        if (y > d)
        {
            cout << -1;
            return 0;
        }
        dis[i].l = x - sqrt(d * d - y * y);
        dis[i].r = x + sqrt(d * d - y * y);
    }
    sort(dis + 1, dis + n + 1, cmp);
    double f = dis[1].r;
    int ans = 1;
    for (int i = 2; i <= n; i++)
    {
        if (f < dis[i].l)
            ans++, f = dis[i].r;
    }
    printf("%d", ans);
    return 0;
}