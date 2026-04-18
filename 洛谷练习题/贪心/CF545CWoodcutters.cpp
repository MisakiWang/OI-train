#include <bits/stdc++.h>
using namespace std;

struct tree
{
    long long id, h, l, r;
} t[100001];
int n, ans = 2, r;

bool cmp(tree x, tree y) { return x.id < y.id; }

int main()
{
    scanf("%d", &n);
    for (int i = 1; i <= n; i++)
        scanf("%lld%lld", &t[i].id, &t[i].h);
    sort(t + 1, t + 1 + n, cmp);
    r = t[1].id;
    for (int i = 2; i < n; i++)
        t[i].l = t[i].id - t[i].h, t[i].r = t[i].id + t[i].h;
    for (int i = 2; i < n; i++)
    {
        if (t[i].l > r)
            ans++, r = t[i].id;
        else
        {
            if (t[i + 1].id > t[i].r)
                ans++, r = t[i].r;
            else
                r = t[i].id;
        }
    }
    if (n == 1)
        return printf("1"), 0;
    return printf("%d", ans), 0;
}