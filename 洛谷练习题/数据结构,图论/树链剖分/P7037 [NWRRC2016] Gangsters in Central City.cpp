#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 5;
int n, m, dep[N], f[N], siz[N], id[N], cnt, top[N], son[N], head[N], num, dfn[N], tmp, pre[N], yz[N], ans1, ft[N], mp[N];

struct edge
{
    int v, nxt;
} e[N << 1];

void add(int u, int v)
{
    e[++num].nxt = head[u];
    e[num].v = v;
    head[u] = num;
}

void dfs1(int x, int fa, int deep)
{
    dep[x] = deep;
    f[x] = fa;
    siz[x] = 1;
    int mson = -1;
    for (int i = head[x]; i; i = e[i].nxt)
    {
        int v = e[i].v;
        if (v == fa)
            continue;
        dfs1(v, x, deep + 1);
        siz[x] += siz[v];
        if (siz[v] > mson)
            son[x] = v, mson = siz[v];
    }
}

void dfs2(int x, int topf)
{
    id[x] = ++cnt;
    top[x] = topf;
    if (!son[x])
        return;
    dfs2(son[x], topf);
    for (int i = head[x]; i; i = e[i].nxt)
    {
        int v = e[i].v;
        if (v == f[x] || v == son[x])
            continue;
        dfs2(v, v);
    }
}

void dfs(int x, int fa, int k)
{
    ft[x] = k;
    dfn[x] = ++tmp;
    pre[tmp] = x;
    bool fg = 0;
    for (int i = head[x]; i; i = e[i].nxt)
    {
        int v = e[i].v;
        if (v == fa)
            continue;
        fg = 1;
        dfs(v, x, k);
        yz[x] += yz[v];
    }
    if (!fg)
        yz[x] = 1;
}

int query1(int x, int y)
{
    while (top[x] != top[y])
    {
        if (dep[top[x]] < dep[top[y]])
            swap(x, y);
        x = f[top[x]];
    }
    if (dep[x] > dep[y])
        swap(x, y);
    return x;
}

int main()
{
    ios::sync_with_stdio(false);
    cin.tie(0);
    cout.tie(0);
    cin >> n >> m;
    for (int i = 2, x; i <= n; i++)
    {
        cin >> x;
        add(i, x), add(x, i);
    }
    for (int i = head[1]; i; i = e[i].nxt)
        dfs(e[i].v, 1, e[i].v);
    dfs1(1, 0, 1), dfs2(1, 1);
    vector<set<int>> st(n + 1);
    int ans2 = 0;
    while (m--)
    {
        char s;
        int xx, x, y, opt = 0, op = 0;
        cin >> s;
        cin >> xx;
        if (st[ft[xx]].size())
        {
            x = *st[ft[xx]].begin(), y = *(--st[ft[xx]].end());
            x = pre[x], y = pre[y];
            opt = query1(x, y);
        }
        if (s == '+')
        {
            st[ft[xx]].insert(dfn[xx]);
            if (mp[ft[xx]] == 0)
                ans1++;
            mp[ft[xx]]++;
        }
        else
        {
            st[ft[xx]].erase(dfn[xx]);
            if (mp[ft[xx]] == 1)
                ans1--;
            mp[ft[xx]]--;
        }
        if (s == '+')
        {
            x = *st[ft[xx]].begin(), y = *(--st[ft[xx]].end());
            x = pre[x], y = pre[y];
            op = query1(x, y);
            // cout << op << " " << yz[op] << " " << opt << " " << yz[opt] << " " << ans2 << endl;
            //  cout << x <<" "<<y<< endl;
            ans2 += yz[op] - yz[opt] - 1;
        }
        else
        {
            if (st[ft[xx]].size())
            {
                x = *st[ft[xx]].begin(), y = *(--st[ft[xx]].end());
                x = pre[x], y = pre[y];
                op = query1(x, y);
            }
            // cout << op << " " << yz[op] << " " << opt << " " << yz[opt] << " " << ans2 << endl;
            ans2 -= yz[opt] - yz[op] - 1;
        }
        cout << ans1 << " " << ans2 << '\n';
    }
}