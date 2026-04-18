#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 201;
char a[N], b[N], c[N];
int pa[N]['z' + 1], pb[N]['z' + 1], pc[N]['z' + 1], f[N][N][N], n;

int dfs(int x, int y, int z)
{
    if (f[x][y][z])
        return f[x][y][z];
    for (int i = 0; i <= 26; i++)
        if (pa[x][i] && pb[y][i] && pc[z][i])
            f[x][y][z] = f[x][y][z] + dfs(pa[x][i], pb[y][i], pc[z][i]);
    if (x || y || z)
        ++f[x][y][z];
    return f[x][y][z];
}

signed main()
{
    scanf("%s %s %s", a + 1, b + 1, c + 1);
    int la = strlen(a + 1), lb = strlen(b + 1), lc = strlen(c + 1);
    for (int i = la - 1; i >= 0; i--)
    {
        for (int j = 0; j < 26; j++)
            pa[i][j] = pa[i + 1][j];
        pa[i][a[i + 1] - 'a'] = i + 1;
    }
    for (int i = lb - 1; i >= 0; i--)
    {
        for (int j = 0; j < 26; j++)
            pb[i][j] = pb[i + 1][j];
        pb[i][b[i + 1] - 'a'] = i + 1;
    }
    for (int i = lc - 1; i >= 0; i--)
    {
        for (int j = 0; j < 26; j++)
            pc[i][j] = pc[i + 1][j];
        pc[i][c[i + 1] - 'a'] = i + 1;
    }
    printf("%lld", dfs(0, 0, 0));
    return 0;
}