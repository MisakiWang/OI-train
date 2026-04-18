#include <bits/stdc++.h>
using namespace std;
const int maxn = 6005;
int h[maxn], f[maxn][3], v[maxn];
vector<int> s[maxn];
void dp(int x)
{
    for (int i = 0; i < s[x].size(); i++)
    {
        int y = s[x][i];
        dp(y);
        f[x][0] += max(f[y][0], f[y][1]);
        f[x][1] += f[y][0];
    }
}
int main()
{
    int n, x, y, root;
    cin >> n;
    for (int i = 1; i <= n; i++)
        cin >> f[i][1];
    for (int i = 1; i < n; i++)
    {
        cin >> x >> y;
        s[y].push_back(x);
        v[x] = 1;
    }
    for (int i = 1; i <= n; i++)
        if (!v[i])
        {
            root = i;
            break;
        }
    dp(root);
    cout << max(f[root][0], f[root][1]);
    return 0;
}