#include <bits/stdc++.h>
using namespace std;

int a[31][31];
int dx[5] = {0, -1, 1, 0, 0};
int dy[5] = {0, 0, 0, -1, 1};
int n;

void dfs(int x, int y)
{
    if (x < 0 || x > n + 1 || y < 0 || y > n + 1 || a[x][y] != 0)
        return;
    a[x][y] = 2;
    for (int i = 1; i <= 4; i++)
        dfs(x + dx[i], y + dy[i]);
}
int main()
{
    cin >> n;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= n; j++)
            cin >> a[i][j];
    for (int i = 1; i <= n; i++)
    {
        bool f = 0;
        for (int j = 1; j <= n; j++)
            if (a[i][j] == 1)
            {
                dfs(i + 1, j + 1);
                f = 1;
                break;
            }
        if (f)
            break;
    }
    for (int i = 1; i <= n; i++)
    {
        for (int j = 1; j <= n; j++)
            cout << a[i][j] << ' ';
        cout << endl;
    }
    return 0;
}