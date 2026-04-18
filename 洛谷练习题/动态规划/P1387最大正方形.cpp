#include <bits/stdc++.h>
using namespace std;
int f[101][101], n, m, ans;
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
        {
            cin >> f[i][j];
            if (f[i][j])
                f[i][j] = min(min(f[i][j - 1], f[i - 1][j]), f[i - 1][j - 1]) + 1, ans = max(ans, f[i][j]);
        }
    cout << ans;
    return 0;
}