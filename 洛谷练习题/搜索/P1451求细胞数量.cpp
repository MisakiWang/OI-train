#include <bits/stdc++.h>
using namespace std;
bool f[101][101];
int n, m, x, q[1001][3], ans;
int dx[4] = {-1, 1, 0, 0};
int dy[4] = {0, 0, -1, 1};
int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
        {
            char s;
            cin >> s;
            x = s - '0';
            if (x)
                f[i][j] = 1;
        }
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
        {
            if (f[i][j])
            {
                ans++;
                int h = 1, t = 1;
                q[t][1] = i, q[t][2] = j;
                while (h <= t)
                {
                    int x = q[h][1], y = q[h++][2];
                    f[x][y] = 0;
                    for (int g = 0; g < 4; g++)
                    {
                        int xx = x + dx[g], yy = y + dy[g];
                        if (f[xx][yy])
                            q[++t][1] = xx, q[t][2] = yy, f[xx][yy] = 0;
                    }
                }
            }
        }
    cout << ans;
    return 0;
}