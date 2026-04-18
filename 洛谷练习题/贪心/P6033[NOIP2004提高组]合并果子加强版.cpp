#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 1e5 + 5;
int t[N], n, ans;
queue<int> q1, q2;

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
    for (int i = 1, x; i <= n; i++)
        x = read(), t[x]++;
    for (int i = 1; i <= N - 5; i++)
        while (t[i])
            q1.push(i), t[i]--;
    int x, y;
    for (int i = 1; i < n; i++)
    {
        if (q1.front() < q2.front() && !q1.empty() || q2.empty())
            x = q1.front(), q1.pop();
        else
            x = q2.front(), q2.pop();
        if (q1.front() < q2.front() && !q1.empty() || q2.empty())
            y = q1.front(), q1.pop();
        else
            y = q2.front(), q2.pop();
        ans += x + y;
        q2.push(x + y);
    }
    return printf("%lld", ans), 0;
}