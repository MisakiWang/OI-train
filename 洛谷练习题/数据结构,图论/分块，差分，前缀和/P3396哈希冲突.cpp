#include <bits/stdc++.h>
using namespace std;

const int N = 500;
int ans[N][N], sum, a[150001], n, m, x, y;
char op;

int main()
{
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i++)
    {
        scanf("%d", &a[i]);
        for (int j = 1; j <= sqrt(n) + 1; j++)
            ans[j][i % j] += a[i];
    }
    while (m--)
    {
        cin >> op;
        scanf("%d%d", &x, &y);
        if (op == 'A')
        {
            if (x * x <= n)
                printf("%d\n", ans[x][y]);
            else
            {
                sum = 0;
                for (int i = y; i <= n; i += x)
                    sum += a[i];
                printf("%d\n", sum);
            }
        }
        if (op == 'C')
        {
            for (int i = 1; i <= sqrt(n) + 1; i++)
                ans[i][x % i] += y - a[x];
            a[x] = y;
        }
    }
    return 0;
}