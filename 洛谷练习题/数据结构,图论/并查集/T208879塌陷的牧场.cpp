#include <bits/stdc++.h>

const int N = 2010;
int n, m, e, q, k, f[4][N][N], ans;
bool vis[N][N];
char op[9];

struct Node
{
    int x, y;
} a[N * 5];

int find1(int o, int x, int y) { return f[o][x][y] == x ? x : f[o][x][y] = find1(o, f[o][x][y], y); }
int find2(int o, int x, int y) { return f[o][x][y] == y ? y : f[o][x][y] = find2(o, x, f[o][x][y]); }

void erase(int x, int y)
{
    if (vis[x][y])
        return;
    vis[x][y] = 1;
    f[0][x][y]--;
    f[1][x][y]++;
    f[2][x][y]--;
    f[3][x][y]++;
    ans++;
}

void up(int k)
{
    for (int i = 1; i <= e; i++)
    {
        int x = a[i].x, y = a[i].y;
        a[i].x -= k;
        if (y < 1 || y > m)
            continue;
        if (x < 1)
            continue;
        if (x > n)
            x = n;
        while (1)
        {
            x = find1(0, x, y);
            if (x < 1 || x < a[i].x)
                break;
            erase(x, y);
        }
    }
}

void down(int k)
{
    for (int i = 1; i <= e; i++)
    {
        int x = a[i].x, y = a[i].y;
        a[i].x += k;
        if (y < 1 || y > m)
            continue;
        if (x > n)
            continue;
        if (x < 1)
            x = 1;
        while (1)
        {
            x = find1(1, x, y);
            if (x > n || x > a[i].x)
                break;
            erase(x, y);
        }
    }
}

void left(int k)
{
    for (int i = 1; i <= e; i++)
    {
        int x = a[i].x, y = a[i].y;
        a[i].y -= k;
        if (x < 1 || x > n)
            continue;
        if (y < 1)
            continue;
        if (y > m)
            y = m;
        while (1)
        {
            y = find2(2, x, y);
            if (y < 1 || y < a[i].y)
                break;
            erase(x, y);
        }
    }
}

void right(int k)
{
    for (int i = 1; i <= e; i++)
    {
        int x = a[i].x, y = a[i].y;
        a[i].y += k;
        if (x < 1 || x > n)
            continue;
        if (y > m)
            continue;
        if (y < 1)
            y = 1;
        while (1)
        {
            y = find2(3, x, y);
            if (y > m || y > a[i].y)
                break;
            erase(x, y);
        }
    }
}

int main()
{
    scanf("%d%d%d%d", &n, &m, &e, &q);
    for (int i = 0; i <= n + 1; i++)
        for (int j = 0; j <= m + 1; j++)
            f[0][i][j] = f[1][i][j] = i, f[2][i][j] = f[3][i][j] = j;
    for (int i = 1; i <= e; i++)
    {
        scanf("%d%d", &a[i].x, &a[i].y);
        erase(a[i].x, a[i].y);
    }
    for (int i = 1; i <= m; i++)
        a[++e].x = 0, a[e].y = i, a[++e].x = n + 1, a[e].y = i;
    for (int i = 1; i <= n; i++)
        a[++e].x = i, a[e].y = 0, a[++e].x = i, a[e].y = m + 1;
    while (q--)
    {
        scanf("%s%d", op, &k);
        ans = 0;
        if (op[0] == 'U')
            down(k);
        if (op[0] == 'D')
            up(k);
        if (op[0] == 'L')
            right(k);
        if (op[0] == 'R')
            left(k);
        printf("%d\n", ans);
    }
    return 0;
}