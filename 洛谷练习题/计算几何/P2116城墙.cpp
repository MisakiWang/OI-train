#include <bits/stdc++.h>
using namespace std;

int n, l, cnt, ans;
double C;
struct node
{
    double x, y;
} p[10001], s[10001];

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
    int tmp = check(p[1], a, p[1], b);
    if (tmp > 0)
        return true;
    if (tmp == 0 && d(p[0], a) < d(p[0], b))
        return true;
    return false;
}

int main()
{
    scanf("%d%d", &n, &l);
    for (int i = 1; i <= n; i++)
    {
        scanf("%lf%lf", &p[i].x, &p[i].y);
        if (p[i].y < p[1].y || (p[i].y == p[1].y && p[i].x < p[1].x))
            swap(p[i].x, p[1].x), swap(p[i].y, p[1].y);
    }
    s[++cnt] = p[1];
    sort(p + 2, p + 1 + n, cmp);
    for (int i = 2; i <= n; i++)
    {
        while (cnt > 1 && check(s[cnt - 1], s[cnt], s[cnt], p[i]) <= 0)
            cnt--;
        s[++cnt] = p[i];
    }
    s[++cnt] = p[1];
    for (int i = 1; i < cnt; i++)
        C += d(s[i], s[i + 1]);
    ans = (int)(C + 2 * l * 3.1415926 + 0.5);
    printf("%d", ans);
    return 0;
}