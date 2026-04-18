#include <bits/stdc++.h>
using namespace std;

const int N = 16;
const double inf = 1.6e+308;
int n, m;
double mp[N][N], f[1 << N][N], ans = inf;
struct node
{
    double x, y;
} t[N];

double ji(node x, node y) { return sqrt(pow(x.x - y.x, 2) + pow(x.y - y.y, 2)); }

int main()
{
    scanf("%d", &n);
    m = (1 << n) - 1;
    for (int i = 1; i <= n; i++)
        scanf("%lf%lf", &t[i].x, &t[i].y);
    t[0].x = t[0].y = 0;
    for (int i = 0; i <= n; i++)
        for (int j = 0; j <= n; j++)
            mp[i][j] = ji(t[i], t[j]);
    for (int i = 0; i <= m; i++)
        for (int j = 0; j <= n; j++)
            f[i][j] = inf;
    f[0][0] = 0.0;
    for (int i = 0; i <= m; i++)
        for (int j = 0; j < n; j++)
        {
            if (i & (1 << j))
            {
                for (int k = 0; k <= n; k++)
                    f[i][j + 1] = min(f[i][j + 1], f[i ^ (1 << j)][k] + mp[k][j + 1]);
            }
        }
    for (int i = 1; i <= n; i++)
        ans = min(ans, f[m][i]);
    return printf("%.2lf", ans), 0;
}