#include <bits/stdc++.h>
using namespace std;

const int N = 5001;
int f[N * 2], n, m, q, ans = 1e9 + 9;

int main()
{
    scanf("%d%d", &n, &q);
    m = q * 2;
    for (int i = 1; i <= m; i++)
        f[i] = 1e9 + 9;
    for (int i = 1; i <= n; i++)
    {
        int c, t, p, c1, t1, a;
        scanf("%d%d%d", &c, &t, &p);
        if (p == 2)
        {
            scanf("%d%d", &c1, &t1);
        }
        scanf("%d", &a);
        if (a)
        {
            if (p == 2)
            {
                for (int j = m; j >= t1; j--)
                {
                    if (f[j - t1] == 1e9 + 9)
                        f[j] = min(f[j], c1);
                    else
                        f[j] = min(f[j], f[j - t1] + c1);
                }
                a -= 1;
                for (int j = 1; j <= a; j++)
                    for (int g = m; g >= t * j; g--)
                    {
                        if (f[g - t * j] == 1e9 + 9)
                            f[g] = min(f[g], c * j);
                        else
                            f[g] = min(f[g], f[g - t * j] + c * j);
                    }
            }
            else
            {
                for (int j = 1; j <= a; j++)
                    for (int g = m; g >= t * j; g--)
                    {
                        if (f[g - t * j] == 1e9 + 9)
                            f[g] = min(f[g], c * j);
                        else
                            f[g] = min(f[g], f[g - t * j] + c * j);
                    }
            }
        }
        else
        {
            a = m / t + 1;
            if (p == 2)
            {
                for (int j = m; j >= t1; j--)
                {
                    if (f[j - t1] == 1e9 + 9)
                        f[j] = min(f[j], c1);
                    else
                        f[j] = min(f[j], f[j - t1] + c1);
                }
                for (int j = 1; j <= a; j++)
                    for (int g = m; g >= t * j; g--)
                    {
                        if (f[g - t * j] == 1e9 + 9)
                            f[g] = min(f[g], c * j);
                        else
                            f[g] = min(f[g], f[g - t * j] + c * j);
                    }
            }
            else
            {
                for (int j = 1; j <= a; j++)
                    for (int g = m; g >= t * j; g--)
                    {
                        if (f[g - t * j] == 1e9 + 9)
                            f[g] = min(f[g], c * j);
                        else
                            f[g] = min(f[g], f[g - t * j] + c * j);
                    }
            }
        }
    }
    for (int i = q; i <= q * 2; i++)
        if (f[i])
            ans = min(ans, f[i]), cout << f[i] << " ";
    printf("%d", ans);
    return 0;
}