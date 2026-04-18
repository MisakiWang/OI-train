#include <bits/stdc++.h>
using namespace std;
int f[100001], num, ans;
int find(int x) { return f[x] == x ? f[x] : f[x] = find(f[x]); }
struct edge
{
    int u, v, w;
} e[2000001];
void add(int u, int v, int w)
{
    e[++num].u = u;
    e[num].v = v;
    e[num].w = w;
}
bool cmp(edge x, edge y) { return x.w < y.w; }
int main()
{
    int n, m;
    cin >> n >> m;
    for (int i = 1; i <= n; i++)
        f[i] = i;
    for (int i = 1; i <= m; i++)
        for (int j = 1; j <= m; j++)
        {
            int w;
            cin >> w;
            if (w && i <= j)
                add(i, j, w);
        }
    sort(e + 1, e + 1 + num, cmp);
    for (int i = 1; i <= num; i++)
    {
        int xx = find(e[i].u), yy = find(e[i].v);
        if (xx != yy)
        {
            f[xx] = yy;
            ans += min(n, e[i].w);
            // cout << e[i].u << " " << e[i].v << endl;
        }
    }
    cout << ans + n;
    return 0;
}