#include <bits/stdc++.h>
using namespace std;

double b, e, c, p, f, ans, maxx, price;
int n;

struct dode
{
    double x, y;
} dis[10];

bool cmp(dode x, dode y) { return x.x < y.x; }

void find(int now, double s)
{
    int minn;
    double minp = 1e9;
    for (int i = now + 1; i <= n; i++)
    {
        if (dis[i].x > dis[now].x + maxx)
            break;
        if (dis[i].y < minp)
        {
            minp = dis[i].y;
            minn = i;
        }
    }
    if (dis[now].y <= minp && dis[now].x + maxx >= b)
    {
        price += ((b - dis[now].x) / e - s) * dis[now].y;
        printf("%.2f", price);
        exit(0);
    }
    if (minp == 1e9)
    {
        printf("No Solution");
        exit(0);
    }
    if (dis[now].y < minp)
    {
        price += (c - s) * dis[now].y;
        s = c - (dis[minn].x - dis[now].x) / e;
    }
    else
    {
        price += ((dis[minn].x - dis[now].x) / e - s) * dis[now].y;
        s = 0.0;
    }
    find(minn, s);
}

int main()
{
    cin >> b >> c >> e >> p >> n;
    dis[0].x = 0;
    dis[0].y = p;
    for (int i = 1; i <= n; i++)
        cin >> dis[i].x >> dis[i].y;
    maxx = c * e;
    sort(dis + 1, dis + n + 1, cmp);
    find(0, 0.0);
    return 0;
}