#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 100001;
int n, a[N], ans, m;
bool vis[N];
struct lian
{
    int l, r, w;
} p[N];
struct node
{
    int id, w;
    bool operator<(node it) const { return w > it.w; }
};
priority_queue<node> q;

void de(int x)
{
    p[x].l = p[p[x].l].l;
    p[x].r = p[p[x].r].r;
    p[p[x].l].r = x;
    p[p[x].r].l = x;
}

signed main()
{
    scanf("%lld%lld", &n, &m);
    for (int i = 1; i <= n; i++)
        scanf("%lld", &a[i]);
    for (int i = 1; i < n; i++)
    {
        p[i].l = i - 1;
        p[i].r = i + 1;
        p[i].w = a[i + 1] - a[i];
        q.push((node){i, p[i].w});
    }
    p[0].w = p[n].w = 1e9;
    for (int i = 1; i <= m; i++)
    {
        while (vis[q.top().id])
            q.pop();
        node k = q.top();
        q.pop();
        ans += k.w;
        vis[p[k.id].l] = vis[p[k.id].r] = 1;
        p[k.id].w = p[p[k.id].l].w + p[p[k.id].r].w - p[k.id].w;
        q.push((node){k.id, p[k.id].w});
        de(k.id);
    }
    return printf("%lld", ans), 0;
}