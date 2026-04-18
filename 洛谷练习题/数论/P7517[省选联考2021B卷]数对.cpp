#include <bits/stdc++.h>
using namespace std;

int n, a[200001], tot[500001], ans[200001], Ans;
bool vis[500001];
const int maxn = 500001;

int main()
{
    scanf("%d", &n);
    for (int i = 1; i <= n; i++)
        scanf("%d", &a[i]), tot[a[i]]++, ans[i] += tot[a[i]] - 1;
    for (int i = 1; i <= n; i++)
        ans[i] *= 2;
    sort(a + 1, a + 1 + n);
    for (int i = 1; i <= n; i++)
    {
        for (int j = 2; a[i] * j <= maxn; j++)
        {
            if (tot[a[i] * j] && !vis[a[i]])
                ans[i] += tot[a[i] * j] * tot[a[i]];
        }
        vis[a[i]] = 1;
    }
    for (int i = 1; i <= n; i++)
        Ans += ans[i];
    printf("%d", Ans);
    return 0;
}