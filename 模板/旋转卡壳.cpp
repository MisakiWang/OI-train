#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 5e4 + 5;
int n, cnt, ans;
struct node
{
    int x, y;
} p[N], s[N];

int check(node a, node b, node c, node d)
{
    return 1ll * (b.x - a.x) * (d.y - c.y) - 1ll * (d.x - c.x) * (b.y - a.y);
}

int d(node a, node b)
{
    return 1ll * (a.x - b.x) * (a.x - b.x) + 1ll * (a.y - b.y) * (a.y - b.y);
}

inline bool cmp(node a, node b)
{
    double tmp = check(p[1], a, p[1], b);
    if (tmp > 0)
        return true;
    if (tmp == 0 && d(p[1], a) < d(p[1], b))
        return true;
    return false;
}

signed main()
{
    scanf("%lld", &n);
    for (int i = 1; i <= n; i++)
    {
        scanf("%lld%lld", &p[i].x, &p[i].y);
        if (i != 1 && (p[i].y < p[1].y || (p[i].y == p[1].y && p[i].x < p[1].x)))
            swap(p[1], p[i]);
    }
    sort(p + 2, p + 1 + n, cmp);
    s[++cnt] = p[1];
    for (int i = 2; i <= n; i++)
    {
        while (cnt > 1 && check(s[cnt - 1], s[cnt], s[cnt], p[i]) <= 0)
            cnt--;
        s[++cnt] = p[i];
    }
    s[0] = s[cnt];
    int k = 2;
    if (cnt == 2)
        return printf("%lld", d(s[1], s[2])), 0;
    for (int i = 0; i < cnt; i++)
    {
        while (check(s[i], s[i + 1], s[i], s[k]) < check(s[i], s[i + 1], s[i], s[(k + 1) % cnt]))
            k = (k + 1) % cnt;
        ans = max(ans, max(d(s[i], s[k]), d(s[i + 1], s[k])));
    }
    return printf("%lld", ans), 0;
}