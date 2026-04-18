#include <bits/stdc++.h>
using namespace std;

const int N = 1e5 + 5;
const int inf = 1e9;
int T, n, dp[N][3], num, head[N];
string s;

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

int minn(int a, int b, int c)
{
    return min(min(a, b), c);
}

void dfs(int u)
{
    dp[u][0] = inf;
    if (s[u] != 'P')
        dp[u][2] = 0;
    else
        dp[u][2] = inf;
    if (s[u] != 'S')
        dp[u][1] = 0;
    else
        dp[u][1] = inf;
    for (int i = head[u]; i; i = e[i].nxt)
    {
        int v = e[i].v;
        dfs(v);
        dp[u][1] += minn(dp[v][1], dp[v][2] + 1, dp[v][0]);
        dp[u][2] += minn(dp[v][2], dp[v][1] + 1, dp[v][0]);
        dp[u][0] += dp[v][0];
    }
    if (s[u] != 'C')
        dp[u][0] = min(dp[u][1] + 1, dp[u][2] + 1);
    else
        dp[u][0] = minn(dp[u][0], dp[u][1] + 1, dp[u][2] + 1);
}

void solve()
{
    memset(head, 0, sizeof(head));
    memset(e, 0, sizeof(e));
    memset(dp, 0, sizeof(dp));
    scanf("%d", &n);
    for (int i = 2, x; i <= n; i++)
    {
        scanf("%d", &x);
        add(x, i);
    }
    cin >> s;
    s = '&' + s;
    dfs(1);
    printf("%d\n", minn(dp[1][0], dp[1][1], dp[1][2]));
}

int main()
{
    scanf("%d", &T);
    while (T--)
    {
        solve();
    }
}