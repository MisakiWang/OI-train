#include <bits/stdc++.h>
using namespace std;

const int N = 1e4 + 4;
int n, mp[4][N], tim, tot, dfn[N], low[N], belong[N], head[N], num;
bool vis[N];
stack<int> s;

struct edge
{
    int u, v, nxt;
} e[N << 1];

void add(int u, int v)
{
    e[++num].nxt = head[u];
    e[num].v = v;
    e[num].u = u;
    //   cout << u << " " << v << endl;
    head[u] = num;
}

void tarjan(int x)
{
    dfn[x] = low[x] = ++tim;
    s.push(x);
    vis[x] = 1;
    for (int i = head[x]; i; i = e[i].nxt)
    {
        int v = e[i].v;
        if (!dfn[v])
        {
            tarjan(v);
            low[x] = min(low[x], low[v]);
        }
        else if (vis[v])
            low[x] = min(low[x], dfn[v]);
    }
    if (dfn[x] == low[x])
    {
        int k;
        tot++;
        do
        {
            k = s.top();
            s.pop();
            vis[k] = 0;
            belong[k] = tot;
        } while (k != x);
    }
}
void solve()
{
    scanf("%d", &n);
    for (int i = 1; i <= 2 * n; i++)
    {
        mp[1][i] = mp[2][i] = mp[3][i] = 0;
        dfn[i] = low[i] = belong[i] = head[i] = vis[i] = 0;
    }
    tot = tim = num = 0;
    memset(e, 0, sizeof(e));
    for (int i = 1; i <= 3; i++)
        for (int j = 1; j <= n; j++)
            scanf("%d", &mp[i][j]);
    for (int i = 1; i <= n; i++)
    {
        int l1, l2, l3;
        if (mp[1][i] > 0)
            l1 = 1;
        else
            l1 = 0, mp[1][i] = -mp[1][i];
        if (mp[2][i] > 0)
            l2 = 1;
        else
            l2 = 0, mp[2][i] = -mp[2][i];
        if (mp[3][i] > 0)
            l3 = 1;
        else
            l3 = 0, mp[3][i] = -mp[3][i];
        add(mp[1][i] + n * (l1 ^ 1), mp[2][i] + n * (l2 & 1));
        add(mp[2][i] + n * (l2 ^ 1), mp[1][i] + n * (l1 & 1));

        add(mp[1][i] + n * (l1 ^ 1), mp[3][i] + n * (l3 & 1));
        add(mp[3][i] + n * (l3 ^ 1), mp[1][i] + n * (l1 & 1));

        add(mp[2][i] + n * (l2 ^ 1), mp[3][i] + n * (l3 & 1));
        add(mp[3][i] + n * (l3 ^ 1), mp[2][i] + n * (l2 & 1));
    }
    for (int i = 1; i <= 2 * n; i++)
        if (!dfn[i])
            tarjan(i);
    for (int i = 1; i <= n; i++)
    {
        // cout << i << " " << belong[i] << " " << belong[i + n] << endl;
        if (belong[i] == belong[i + n])
        {
            printf("NO\n");
            return;
        }
    }
    printf("YES\n");
    /*for (int i = 1; i <= n; i++)
        printf("%d ", belong[i] < belong[i + n]);
    cout << endl;*/
    return;
}

int main()
{
    int T;
    cin >> T;
    while (T--)
        solve();
}
/* 1  1
    3 3
    1 4
    2 3
    2 1
    3 4
    2 2
    4 4
    4 2
    4 2
*/
