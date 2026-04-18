#include <bits/stdc++.h>
using namespace std;
long long a[300001], b[300001];
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; i++)
        cin >> a[i];
    for (int i = 1; i <= m; i++)
        cin >> b[i];
    sort(a + 1, a + 1 + n);
    sort(b + 1, b + 1 + m);
    long long ans = a[1] * (m - 1) + b[1] * (n - 1);
    long long la = 2, lb = 2, l = 1, r = 1;
    while (la <= n && lb <= m)
    {
        if (a[la] <= b[lb])
            ans += a[la++] * (m - l), r++;
        else
            ans += b[lb++] * (n - r), l++;
    }
    cout << ans;
    return 0;
}