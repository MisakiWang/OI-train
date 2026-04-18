#include <bits/stdc++.h>
using namespace std;
int f[10001], tot, ans[30001];
set<int>::iterator j;
set<int> q[30001];
struct bian
{
    int u, v, w;
} b[50001];
int find(int x)
{
    if (f[x] != x)
        f[x] = find(f[x]);
    return f[x];
}
bool cmp(bian x, bian y) { return x.w > y.w; }
int main()
{
    int n, m, k;
    cin >> n >> m;
    for (int i = 1; i <= n; i++)
        f[i] = i;
    for (int i = 1; i <= m; i++)
        cin >> b[i].u >> b[i].v >> b[i].w;
    sort(b + 1, b + 1 + m, cmp);
    cin >> k;
    for (int i = 0; i <= k; i++)
        ans[i] = -1;
    for (int i = 1, x, y; i <= k; i++)
    {
        cin >> x >> y;
        q[x].insert(i);
        q[y].insert(i);
    }
    for (int i = 1; i <= m; i++)
    {
        int xx = find(b[i].u), yy = find(b[i].v);
        if (xx == yy)
            continue;
        if (q[xx].size() > q[yy].size())
            swap(xx, yy);
        vector<int> mp;
        for (j = q[xx].begin(); j != q[xx].end(); j++)
        {
            int a = *j;
            if (q[yy].count(a))
                ans[a] = b[i].w, mp.push_back(a);
            q[yy].insert(a);
        }
        for (int i = 0; i < mp.size(); i++)
            q[yy].erase(mp[i]);
        f[xx] = yy;
    }
    for (int i = 1; i <= k; i++)
        cout << ans[i] << endl;
    return 0;
}