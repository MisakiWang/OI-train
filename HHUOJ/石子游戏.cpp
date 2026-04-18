#include <bits/stdc++.h>
using namespace std;

const int N = 2e5 + 5;
int T, n, x, a[N], pre[N], ans, cnt[N];

int main()
{
    scanf("%d", &T);
    while (T--)
    {
        ans = 0;
        memset(a, 0, sizeof(a));
        memset(pre, 0, sizeof(pre));
        memset(cnt, 0, sizeof(cnt));
        scanf("%d%d", &n, &x);
        for (int i = 1; i <= n; i++)
        {
            scanf("%d", &a[i]), pre[i] = (pre[i - 1] + a[i]) % x;
            ans += (cnt[pre[i]]++);
        }
        printf("%d\n", ans + cnt[0]);
    }
}
// 1 0 3 0