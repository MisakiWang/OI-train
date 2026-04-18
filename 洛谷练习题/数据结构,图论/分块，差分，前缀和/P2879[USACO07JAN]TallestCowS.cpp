#include <bits/stdc++.h>
using namespace std;

int d[10001], a, h, r, n, x, y, f[10001];
bool vis[10001][10001];

int main()
{
    scanf("%d%d%d%d", &n, &a, &h, &r);
    f[a] = h;
    for (int i = 1; i <= r; i++)
    {
        scanf("%d%d", &x, &y);
        if (x > y)
            swap(x, y);
        if (!vis[x][y])
            d[x + 1]--, d[y]++, vis[x][y] = 1;
    }
    for (int i = a - 1; i >= 1; i--)
        f[i] = f[i + 1] - d[i + 1];
    for (int i = a + 1; i <= n; i++)
        f[i] = f[i - 1] + d[i];
    for (int i = 1; i <= n; i++)
        printf("%d\n", f[i]);
    return 0;
}