#include <bits/stdc++.h>
using namespace std;

struct dian
{
    int x, y;
} d[5050];
bool cmp1(dian x, dian y)
{
    if (x.x != y.x)
        return x.x < y.x;
    return x.y < y.y;
}
bool cmp(dian x, dian y)
{
    if (x.y != y.y)
        return x.y < y.y;
    return x.x < y.x;
}

int l, w, n, ans;

int main()
{
    scanf("%d%d%d", &l, &w, &n);
    for (int i = 1; i <= n; i++)
        scanf("%d%d", &d[i].x, &d[i].y);
    d[++n].x = 0, d[n].y = 0;
    d[++n].x = 0, d[n].y = w;
    d[++n].x = l, d[n].y = 0;
    d[++n].x = l, d[n].y = w;
    int x1, x2, y1, y2;
    sort(d + 1, d + 1 + n, cmp1);
    for (int i = 1; i <= n; i++)
    {
        x1 = d[i].x, y1 = 0, y2 = w;
        for (int j = i + 1; j <= n; j++)
        {
            x2 = d[j].x;
            ans = max(ans, (x2 - x1) * (y2 - y1));
            if (d[i].y < d[j].y)
                y2 = min(y2, d[j].y);
            else
                y1 = max(y1, d[j].y);
        }
    }
    for (int i = n; i; i--)
    {
        x1 = d[i].x, y1 = 0, y2 = w;
        for (int j = i - 1; j; j--)
        {
            x2 = d[j].x;
            ans = max(ans, (x2 - x1) * (y2 - y1));
            if (d[i].y < d[j].y)
                y2 = min(y2, d[j].y);
            else
                y1 = max(y1, d[j].y);
        }
    }
    sort(d + 1, d + 1 + n, cmp);
    for (int i = 1; i < n; i++)
        ans = max(ans, l * (d[i + 1].y - d[i].y));
    printf("%d", ans);
    return 0;
}