#include <bits/stdc++.h>
using namespace std;
int mp[100001][2], a[100001], b[100001], f[100001], dis[100001], n, num, ans;
void dfs(int s)
{
    if (mp[s][0])
        dfs(mp[s][0]);
    a[++num] = dis[s];
    if (mp[s][1])
        dfs(mp[s][1]);
}
int find(int x)
{
    int l = 1, r = ans, tot = 0;
    while (l <= r)
    {
        int mid = (l + r) >> 1;
        if (b[mid] <= x)
            l = mid + 1, tot = mid;
        else
            r = mid - 1;
    }
    return tot;
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; i++)
        cin >> dis[i];
    for (int i = 2, x, y; i <= n; i++)
        cin >> x >> y, mp[x][y] = i;
    dfs(1);
    for (int i = 1; i <= n; i++)
        a[i] -= i;
    for (int i = 1; i <= n; i++)
    {
        f[i] = find(a[i]) + 1;
        b[f[i]] = a[i];
        ans = max(ans, f[i]);
    }
    cout << n - ans;
    return 0;
}