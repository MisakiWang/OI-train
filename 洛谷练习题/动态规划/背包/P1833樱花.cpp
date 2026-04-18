#include <bits/stdc++.h>
using namespace std;

int f[1001], nx, ny, ex, ey, T, n, t[10001], c[10001], p[10001];
char op, a;

int main()
{
    scanf("%d:%d%d:%d%d", &nx, &ny, &ex, &ey, &n);
    T = (ex * 60 + ey) - (nx * 60 + ny);
    for (int i = 1; i <= n; i++)
        scanf("%d%d%d", &t[i], &c[i], &p[i]);
    for (int i = 1; i <= n; i++)
        if (p[i] == 0)
            for (int j = t[i]; j <= T; j++)
                f[j] = max(f[j], f[j - t[i]] + c[i]);
        else
            for (int k = 1; k <= p[i]; k++)
                for (int j = T; j >= t[i]; j--)
                    f[j] = max(f[j], f[j - t[i]] + c[i]);
    printf("%d", f[T]);
    return 0;
}