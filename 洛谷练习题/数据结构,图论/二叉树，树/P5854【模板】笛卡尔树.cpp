#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 1e7 + 7;
int s[N], ls[N], rs[N], n, a[N], top, pos, ans1, ans2;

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

signed main()
{
    n = read();
    for (int i = 1; i <= n; i++)
    {
        a[i] = read();
        pos = top;
        while (pos && a[s[pos]] > a[i])
            pos--;
        if (pos)
            rs[s[pos]] = i;
        if (pos < top)
            ls[i] = s[pos + 1];
        s[++pos] = i;
        top = pos;
    }
    for (int i = 1; i <= n; i++)
        ans1 ^= i * (ls[i] + 1), ans2 ^= i * (rs[i] + 1);
    printf("%lld %lld", ans1, ans2);
    return 0;
}