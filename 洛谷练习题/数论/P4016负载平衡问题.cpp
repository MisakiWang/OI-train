#include <bits/stdc++.h>
using namespace std;

int ans, a[101], pre[101], n, num;

int main()
{
    scanf("%d", &n);
    for (int i = 1; i <= n; i++)
        scanf("%d", &a[i]), num += a[i];
    num /= n;
    for (int i = 1; i <= n; i++)
        a[i] -= num, pre[i] = pre[i - 1] + a[i];
    sort(pre + 1, pre + 1 + n);
    for (int i = 1; i <= n; i++)
        ans += abs(pre[n / 2 + 1] - pre[i]);
    printf("%d", ans);
    return 0;
}