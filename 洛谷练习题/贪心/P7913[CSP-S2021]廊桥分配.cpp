#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 5;
int n, mn, mw, f1[N], f2[N], ans, ans1[N], ans2[N];

struct nei
{
    int l, r;
} ne[N];

struct wai
{
    int l, r;
} wa[N];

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

bool cmp1(nei x, nei y)
{
    return x.l < y.l;
}

bool cmp2(wai x, wai y)
{
    return x.l < y.l;
}

int main()
{
    n = read(), mn = read(), mw = read();
    for (int i = 1; i <= mn; i++)
        ne[i].l = read(), ne[i].r = read();
    for (int i = 1; i <= mw; i++)
        wa[i].l = read(), wa[i].r = read();
    sort(ne + 1, ne + 1 + mn, cmp1);
    sort(wa + 1, wa + 1 + mw, cmp2);
    for (int i = 1; i <= mn; i++)
    {
        for (int j = 1; j <= n; j++)
            if (ne[i].l > f1[j])
            {
                f1[j] = ne[i].r;
                ans1[j]++;
                break;
            }
    }
    for (int i = 1; i <= mw; i++)
    {
        for (int j = 1; j <= n; j++)
        {
            if (wa[i].l > f2[j])
            {
                f2[j] = wa[i].r;
                ans2[j]++;
                break;
            }
        }
    }
    for (int i = 2; i <= n; i++)
        ans1[i] = ans1[i] + ans1[i - 1], ans2[i] = ans2[i] + ans2[i - 1];
    for (int i = 0; i <= n; i++)
        ans = max(ans, ans1[i] + ans2[n - i]);
    printf("%d", ans);
    return 0;
}