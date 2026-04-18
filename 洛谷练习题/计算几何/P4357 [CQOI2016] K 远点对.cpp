#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 1e5 + 5;
int n, cnt, ans, K, num;
priority_queue<int, vector<int>, greater<int>> q;
struct node
{
    int x, y, id;
    bool vis;
} p[N], s[N], f[N];

inline int read()
{
    int X = 0, w = 0;
    char ch = 0;
    while (!isdigit(ch))
    {
        w |= ch == '-', ch = getchar();
    }
    while (isdigit(ch))
        X = (X << 3) + (X << 1) + (ch ^ 48), ch = getchar();
    return w ? -X : X;
}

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
    int tmp = check(p[1], a, p[1], b);
    if (tmp > 0)
        return true;
    if (tmp == 0 && d(p[1], a) < d(p[1], b))
        return true;
    return false;
}

void kq()
{
    sort(p + 2, p + 1 + num, cmp);
    cnt = 0, ans = -1;
    s[++cnt] = p[1];
    for (int i = 2; i <= num; i++)
    {
        while (cnt > 1 && check(s[cnt - 1], s[cnt], s[cnt], p[i]) <= 0)
            cnt--;
        s[++cnt] = p[i];
    }
    s[0] = s[cnt];
    int k = 2, l = 1, r = 2;
    if (cnt == 2)
        l = s[1].id, r = s[2].id, ans = d(s[1], s[2]);
    else
        for (int i = 0; i < cnt; i++)
        {
            while (check(s[i], s[i + 1], s[i], s[k]) < check(s[i], s[i + 1], s[i], s[(k + 1) % cnt]))
                k = (k + 1) % cnt;
            if (d(s[i], s[k]) > ans)
                l = s[i].id, r = s[k].id, ans = d(s[i], s[k]);
            if (d(s[i + 1], s[i]) > ans)
                l = s[i + 1].id, r = s[k].id, ans = d(s[i + 1], s[k]);
        }
    f[l].vis = f[r].vis = 0;
    q.push(ans);
    if (q.size() > K)
        q.pop();
    // cout << l << " " << r << " " << ans << endl;
    for (int i = 1; i <= n; i++)
    {
        if (f[i].vis)
        {
            q.push(d(f[i], f[l]));
            if (q.size() > K)
                q.pop();
            //  cout << i << ": " << d(a[i], a[l])  << endl;
        }
    }
    for (int i = 1; i <= n; i++)
    {
        if (f[i].vis)
        {
            q.push(d(f[i], f[r]));
            if (q.size() > K)
                q.pop();
            // cout <<i << ": "  << d(a[i], a[r]) << endl;
        }
    }
    // cout << endl;
}

signed main()
{
    n = read(), K = read();
    for (int i = 1; i <= n; i++)
        f[i].x = read(), f[i].y = read(), f[i].id = i, f[i].vis = 1;
    int T = min(K, n / 2);
    while (T--)
    {
        num = 0;
        for (int i = 1; i <= n; i++)
            if (f[i].vis)
                p[++num] = f[i];
        for (int i = 1; i <= num; i++)
            if (i != 1 && (p[i].y < p[1].y || (p[i].y == p[1].y && p[i].x < p[1].x)))
                swap(p[1], p[i]);
        kq();
    }
    printf("%lld\n", q.top());
}