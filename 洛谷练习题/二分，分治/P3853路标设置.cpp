    #include <bits/stdc++.h>
using namespace std;
int a[1000000], b[1000000];
int n, m;
bool check(int x)
{
    int tot = 0, k = 0, t = 0, s;
    for (int i = 1; i <= n + 1; i++)
    {
        int cha = a[i] - a[i - 1];
        if (cha > x)
        {
            tot = tot + cha / x;
            if (cha % x == 0)
                tot--;
        }
    }
    if (tot > m)
        return false;
    else
        return true;
}
int main()
{
    int len;
    cin >> len >> n >> m;
    for (int i = 1; i <= n; i++)
        cin >> a[i];
    a[n + 1] = len;
    int l, r, mid, ans;
    l = 1;
    r = len;
    while (l <= r)
    {
        mid = (l + r) / 2;
        if (check(mid))
        {
            ans = mid;
            r = mid - 1;
        }
        else
            l = mid + 1;
    }
    cout << ans;
    return 0;
}