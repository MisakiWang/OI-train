#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 5;
int T, n, k, head[N], num, siz[N], kk;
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

void dfs(int u, int fa, int x)
{
    for (int i = head[u]; i; i = e[i].nxt)
    {
        int v = e[i].v;
        if (v == fa)
            continue;
        dfs(v, u, x);
        siz[u] += siz[v];
    }
    if (siz[u] >= x && u != 1)
    {
        kk++, siz[u] = 0;
        return;
    }
}

bool check(int x)
{
    for (int i = 1; i <= n; i++)
        siz[i] = 1;
    kk = 0;
    dfs(1, 0, x);
    if (kk > k || (kk == k && siz[1] >= x))
        return 1;
    else
        return 0;
}

int main()
{
    scanf("%d", &T);
    while (T--)
    {
        scanf("%d%d", &n, &k);
        for (int i = 1; i <= n; i++)
            siz[i] = 1;
        num = 0;
        memset(head, 0, sizeof(head));
        memset(e, 0, sizeof(e));
        for (int i = 1, u, v; i < n; i++)
            scanf("%d%d", &u, &v), add(u, v), add(v, u);
        int l = 1, r = n / (k + 1) + 1, ans = 0;
        while (r - l > 1)
        {
            int mid = (l + r) >> 1;
            if (check(mid))
                l = mid;
            else
                r = mid;
            // cout << ans << " " << kk << " " << siz[1] << endl;
        }
        printf("%d\n", l);
    }
    return 0;
}