#include <bits/stdc++.h>
using namespace std;

const int N = 2e5 + 5;
int n, h[N], head[N], num, rt, ans;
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

int dfs(int x, int fa)
{
    int max1 = 0, max2 = 0;
    for (int i = head[x]; i; i = e[i].nxt)
    {
        int v = e[i].v;
        if (v == fa)
            continue;
        max2 = max(max2, dfs(v, x));
        if (max2 > max1)
            swap(max2, max1);
    }
    if (x == rt)
        ans += max(0, h[x] - max1), ans += max(0, h[x] - max2);
    else
        ans += max(0, h[x] - max1), max1 = max(max1, h[x]);
    return max1;
}

int main()
{
    scanf("%d", &n);
    for (int i = 1; i <= n; i++)
        scanf("%d", &h[i]), h[i] > h[rt] ? rt = i : rt;
    for (int i = 1, x, y; i < n; i++)
    {
        scanf("%d%d", &x, &y);
        add(x, y), add(y, x);
    }
    dfs(rt, 0);
    // for (int i = 1; i <= n; i++)
    //     cout << h[i] << " ";
    // cout << endl;
    printf("%d", ans);
}