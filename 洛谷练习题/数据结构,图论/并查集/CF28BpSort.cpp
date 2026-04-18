#include <bits/stdc++.h>
using namespace std;

const int N = 101;
int f[N], a[N], n;

int find(int x) { return f[x] = f[x] == x ? x : find(f[x]); }

void hb(int x, int y)
{
    int xx = find(x), yy = find(y);
    if (xx != yy)
        f[xx] = yy;
}

int main()
{
    scanf("%d", &n);
    for (int i = 1; i <= n; i++)
        scanf("%d", &a[i]), f[i] = i;
    for (int i = 1, x; i <= n; i++)
    {
        scanf("%d", &x);
        if (i - x >= 1)
            hb(i, i - x);
        if (i + x <= n)
            hb(i, i + x);
    }
    for (int i = 1; i <= n; i++)
        if (find(i) != find(a[i]))
            return printf("NO"), 0;
    return printf("YES"), 0;
}