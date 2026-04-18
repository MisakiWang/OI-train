#include <bits/stdc++.h>
#define int long long
using namespace std;

int n, m, ans;
multiset<int> s;

struct COW
{
    int a, b, id;
} a[200010];

bool cmp(COW a, COW b)
{
    if (a.b == b.b)
        return a.id > b.id;
    return a.b > b.b;
}
signed main()
{
    scanf("%lld%lld", &n, &m);
    for (int i = 1; i <= n; i++)
    {
        scanf("%lld%lld", &a[i].a, &a[i].b);
        a[i].id = 0;
    }
    for (int i = n + 1; i <= n + m; i++)
    {
        scanf("%lld%lld", &a[i].a, &a[i].b);
        a[i].id = 1;
    }
    n += m;
    sort(a + 1, a + n + 1, cmp);
    for (int i = 1; i <= n; i++)
    {
        if (a[i].id == 1)
            s.insert(a[i].a);
        else
        {
            set<int>::iterator it = s.lower_bound(a[i].a);
            if (s.empty() || it == s.end())
            {
                printf("-1");
                return 0;
            }
            ans += *it;
            s.erase(it);
        }
    }
    printf("%lld", ans);
    return 0;
}