#include <bits/stdc++.h>
using namespace std;

int n, m, r[51], w[51], b[51], ans = 1e9;
char mp[51][51];
struct PRE
{
    int r, w, b;
} pre[51];

int main()
{
    cin >> n >> m;
    for (int i = 1; i <= n; i++)
        for (int j = 1; j <= m; j++)
            cin >> mp[i][j];
    for (int i = 1; i <= n; i++)
    {
        int cntr = 0, cntb = 0, cntw = 0;
        for (int j = 1; j <= m; j++)
        {
            if (mp[i][j] == 'R')
                cntr++;
            if (mp[i][j] == 'B')
                cntb++;
            if (mp[i][j] == 'W')
                cntw++;
        }
        r[i] = m - cntr;
        b[i] = m - cntb;
        w[i] = m - cntw;
    }
    for (int i = 1; i <= n; i++)
    {
        pre[i].r = pre[i - 1].r + r[i];
        pre[i].b = pre[i - 1].b + b[i];
        pre[i].w = pre[i - 1].w + w[i];
    }
    for (int i = 1; i <= n-2; i++)
        for (int j = i + 1; j <= n-1; j++)
            ans = min(ans, pre[i].w + pre[j].b - pre[i].b + pre[n].r - pre[j].r);
    cout << ans;
}