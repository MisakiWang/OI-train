#include <bits/stdc++.h>
using namespace std;

const int mod = 1e8, N = 201;
char a[N], b[N], c[N];
int pa[N]['z' + 1], pb[N]['z' + 1], pc[N]['z' + 1], f[N][N][N], n;

int dfs(int x, int y, int z)
{
    if (f[x][y][z])
        return f[x][y][z] % mod;
    for (int i = 0; i < 26; i++)
        if (pa[x][i] && pb[y][i] && pc[z][i])
            f[x][y][z] = (f[x][y][z] + dfs(pa[x][i], pb[y][i], pc[z][i]) % mod) % mod;
    if (x || y || z)
        ++f[x][y][z];
    return f[x][y][z] % mod;
}

int main()
{
    scanf("%d", &n);
    scanf("%s %s %s", a + 1, b + 1, c + 1);
    for (int i = n - 1; i >= 0; i--)
    {
        for (int j = 0; j < 26; j++)
            pa[i][j] = pa[i + 1][j];
        pa[i][a[i + 1] - 'a'] = i + 1;
    }
    for (int i = n - 1; i >= 0; i--)
    {
        for (int j = 0; j < 26; j++)
            pb[i][j] = pb[i + 1][j];
        pb[i][b[i + 1] - 'a'] = i + 1;
    }
    for (int i = n - 1; i >= 0; i--)
    {
        for (int j = 0; j < 26; j++)
            pc[i][j] = pc[i + 1][j];
        pc[i][c[i + 1] - 'a'] = i + 1;
    }
    printf("%d", dfs(0, 0, 0) % mod);
    return 0;
}