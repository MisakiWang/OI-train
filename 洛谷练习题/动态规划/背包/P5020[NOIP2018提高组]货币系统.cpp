#include <bits/stdc++.h>
using namespace std;

const int N = 101;
const int maxn = 1e6 + 6;
int T, n, a[N], ans;
bool f[maxn];

int main()
{
    scanf("%d", &T);
    while (T--)
    {
        ans = 0;
        memset(a, 0, sizeof(a));
        memset(f, 0, sizeof(f));
        scanf("%d", &n);
        for (int i = 1; i <= n; i++)
            scanf("%d", &a[i]);
        sort(a + 1, a + 1 + n);
        f[0] = 1;
        for (int i = 1; i <= n; i++)
            for (int j = a[i]; j <= maxn - 2; j++)
            {
                if (f[j] && j == a[i])
                    break;
                if (!f[j] && j == a[i])
                    ans++;
                if (f[j - a[i]])
                    f[j] = 1;
            }
        printf("%d\n", ans);
    }
    return 0;
}