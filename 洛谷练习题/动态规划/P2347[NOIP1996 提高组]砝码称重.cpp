#include <bits/stdc++.h>
using namespace std;

int a[10], w[10] = {0, 1, 2, 3, 5, 10, 20}, f[1001], ans;

int main()
{
    for (int i = 1; i <= 6; i++)
        scanf("%d", &a[i]);
    f[0] = 1;
    for (int i = 1; i <= 6; i++)
        for (int j = 1; j <= a[i]; j++)
            for (int k = 1000; k >= 0; k--)
                if (f[k])
                    f[k + w[i]] = 1;
    for (int i = 1; i <= 1000; i++)
        if (f[i])
            ans++;
    printf("Total=%d", ans);
    return 0;
}