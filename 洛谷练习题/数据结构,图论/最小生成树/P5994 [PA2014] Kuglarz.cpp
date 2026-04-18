#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 2e3 + 3;
int n, f[N], c[N][N], cnt;

struct edge
{
    int u, v, w;
} e[N * N];

bool cmp(edge a, edge b)
{
    return a.w < b.w;
}

int find(int x) { return f[x] == x ? x : f[x] = find(f[x]); }

signed main()
{
    scanf("%lld", &n);
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= (n - i + 1); j++)
            scanf("%lld", &c[i][j]);
    for (int i = 1; i <= n; i++)
        for (int j = i; j <= n; j++)
            e[++cnt].u = i - 1, e[cnt].v = j, e[cnt].w = c[i][j - i + 1];
    // for (int i = 1; i <= cnt; i++)
    //     cout << e[i].w << endl;
    sort(e + 1, e + 1 + cnt, cmp);
    for (int i = 0; i <= n; i++)
        f[i] = i;
    int num = 0, ans = 0;
    for (int i = 1; i <= cnt; i++)
    {
        int u = e[i].u, v = e[i].v;
        int xx = find(u), yy = find(v);
        if (xx != yy)
        {
            f[xx] = yy;
            num++;
            ans += e[i].w;
            if (num == n)
                break;
        }
    }
    printf("%lld", ans);
}