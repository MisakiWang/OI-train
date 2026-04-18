#include <bits/stdc++.h>
using namespace std;

int n, ans, f[50001];
struct node
{
    int x, y;
} nd[50001];

bool cmp(node x, node y)
{
    if (x.x == y.x)
        return x.y > y.y;
    return x.x > y.x;
}

int main()
{
    scanf("%d", &n);
    for (int i = 1; i <= n; i++)
        scanf("%d%d", &nd[i].x, &nd[i].y);
    sort(nd + 1, nd + 1 + n, cmp);
    for (int i = 1; i <= n; i++)
    {
        for (int j = i - 1; j >= 0; j--)
            if (nd[i].y > nd[j].y)
                f[i] = max(f[i], f[j] + 1);
        ans = max(ans, f[i]);
    }
    return printf("%d", ans), 0;
}