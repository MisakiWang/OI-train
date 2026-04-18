#include <bits/stdc++.h>
using namespace std;

int n, cnt;
double ans;
struct node
{
    double x, y;
} s[100001], k[100001];

double check(node a, node b, node c, node d)
{
    return (b.x - a.x) * (d.y - c.y) - (d.x - c.x) * (b.y - a.y);
}

double d(node a, node b)
{
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

bool cmp(node a, node b)
{
    double tmp = check(k[1], a, k[1], b);
    if (tmp > 0)
        return true;
    if (tmp == 0 && d(k[1], a) < d(k[1], b))
        return true;
    return false;
}

int main()
{
    scanf("%d", &n);
    for (int i = 1; i <= n; i++)
    {
        scanf("%lf%lf", &k[i].x, &k[i].y);
        if (i != 1 && (k[i].y < k[1].y || (k[i].y == k[1].y && k[i].x < k[1].x)))
            swap(k[i].x, k[1].x), swap(k[i].y, k[1].y);
    }
    sort(k + 2, k + 1 + n, cmp);
    s[1] = k[1];
    cnt = 1;
    for (int i = 2; i <= n; i++)
    {
        while (cnt > 1 && check(s[cnt - 1], s[cnt], s[cnt], k[i]) <= 0)
            cnt--;
        s[++cnt] = k[i];
    }
    s[++cnt] = k[1];
    for (int i = 1; i < cnt; i++)
        ans += d(s[i], s[i + 1]);
    return printf("%.2lf", ans), 0;
}