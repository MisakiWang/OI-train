#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 5;
int n, a[N], c[N], min1 = 1e9, min2 = 1e9, max1, max2;

bool check(int k)
{
    multiset<int> s, t;
    for (int i = 1; i <= n; i++)
    {
        if (c[i])
        {
            if (!t.size())
            {
                s.insert(a[i]);
                continue;
            }
            int cnt = k - a[i];
            auto op = t.lower_bound(cnt);
            //  cout<<*op<<endl;
            if (op == t.end())
                return false;
            int o = *op;
            t.erase(o);
        }
        else
        {
            if (!s.size())
            {
                t.insert(a[i]);
                continue;
            }
            int cnt = k - a[i];
            auto op = s.lower_bound(cnt);
            if (op == s.end())
                return false;
            int o = *op;
            s.erase(o);
        }
    }
    return true;
}

int main()
{
    scanf("%d", &n);
    for (int i = 1; i <= n; i++)
        scanf("%d", &a[i]);
    for (int i = 1; i <= n; i++)
    {
        scanf("%d", &c[i]);
        if (c[i])
            min1 = min(min1, a[i]), max1 = max(max1, a[i]);
        else
            min2 = min(min2, a[i]), max2 = max(max2, a[i]);
    }
    int l = min1 + min2, r = max1 + max2;
    while (l <= r)
    {
        int mid = (l + r) >> 1;
        // cout<<mid<<endl;
        if (check(mid))
            l = mid + 1;
        else
            r = mid - 1;
    }
    printf("%d", r);
    return 0;
}