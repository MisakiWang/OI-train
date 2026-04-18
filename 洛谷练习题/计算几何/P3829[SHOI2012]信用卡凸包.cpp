#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 5;
int n, cnt, num;
double a, b, r, C, ans;
struct node
{
    double x, y;
} p[N], s[N];

double d(node a, node b)
{
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

double check(node a, node b, node c, node d)
{
    return (b.x - a.x) * (d.y - c.y) - (d.x - c.x) * (b.y - a.y);
}

bool cmp(node a, node b)
{
    double tmp = check(p[1], a, p[1], b);
    if (tmp > 0)
        return true;
    if (tmp == 0 && d(p[0], a) < d(p[0], b))
        return true;
    return false;
}

void add(double x, double y, double k)
{
    double sink = sin(k), cosk = cos(k);
    p[++num].x = x - b * cosk - a * sink, p[num].y = y + a * cosk - b * sink;
    p[++num].x = x - b * cosk + a * sink, p[num].y = y - a * cosk - b * sink;
    p[++num].x = x + b * cosk - a * sink, p[num].y = y + a * cosk + b * sink;
    p[++num].x = x + b * cosk + a * sink, p[num].y = y - a * cosk + b * sink;
    for (int i = num - 3; i <= num; i++)
    {
        if (i == num - 3 && num - 3 == 1)
            continue;
        if (p[i].y < p[1].y || (p[i].y == p[1].y && p[i].x < p[1].x))
            swap(p[i].x, p[1].x), swap(p[i].y, p[1].y);
    }
}

int main()
{
    scanf("%d%lf%lf%lf", &n, &a, &b, &r);
    a = (a - 2 * r) / 2, b = (b - 2 * r) / 2;
    for (int i = 1; i <= n; i++)
    {
        double x, y, k;
        scanf("%lf%lf%lf", &x, &y, &k);
        add(x, y, k);
    }
    s[++cnt] = p[1];
    sort(p + 2, p + 1 + num, cmp);
    for (int i = 2; i <= num; i++)
    {
        while (cnt > 1 && check(s[cnt - 1], s[cnt], s[cnt], p[i]) <= 0)
            cnt--;
        s[++cnt] = p[i];
    }
    s[++cnt] = p[1];
    for (int i = 1; i < cnt; i++)
        C += d(s[i], s[i + 1]);
    ans = C + 2 * r * 3.141592653589793;
    return printf("%.2lf", ans), 0;
}