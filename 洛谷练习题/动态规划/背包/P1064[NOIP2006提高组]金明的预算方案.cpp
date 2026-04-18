#include <bits/stdc++.h>
using namespace std;

int n, m, v[61][3], p[61][3], f[40001];

int main()
{
    scanf("%d%d", &n, &m);
    for (int i = 1, x, y, pr; i <= m; i++)
    {
        scanf("%d%d%d", &pr, &x, &y);
        if (!y)
            v[i][0] = pr, p[i][0] = x;
        else
        {
            if (!v[y][1])
                v[y][1] = pr, p[y][1] = x;
            else
                v[y][2] = pr, p[y][2] = x;
        }
    }
    for (int i = 1; i <= m; i++)
        for (int j = n; j >= 0; j--)
        {
            if (j >= v[i][0])
                f[j] = max(f[j], f[j - v[i][0]] + v[i][0] * p[i][0]);
            if (j >= v[i][0] + v[i][1])
                f[j] = max(f[j], f[j - v[i][0] - v[i][1]] + v[i][0] * p[i][0] + v[i][1] * p[i][1]);
            if (j >= v[i][0] + v[i][2])
                f[j] = max(f[j], f[j - v[i][0] - v[i][2]] + v[i][0] * p[i][0] + v[i][2] * p[i][2]);
            if (j >= v[i][0] + v[i][2] + v[i][1])
                f[j] = max(f[j], f[j - v[i][0] - v[i][1] - v[i][2]] + v[i][0] * p[i][0] + v[i][2] * p[i][2] + v[i][1] * p[i][1]);
        }
    printf("%d", f[n]);
    return 0;
}