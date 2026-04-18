#include <bits/stdc++.h>
using namespace std;

int f[1001], e[1001], n, m, a, b, ans;
bool vis[1001];
char s;

int find(int x) { return f[x] == x ? x : find(f[x]); }
void bing(int x, int y)
{
    int xx = find(x), yy = find(y);
    if (xx != yy)
        f[xx] = yy;
}

int main()
{
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= n; i++)
        f[i] = i;
    for (int i = 1; i <= m; i++)
    {
        cin >> s;
        scanf("%d%d", &a, &b);
        if (s == 'F')
            bing(a, b);
        if (s == 'E')
        {
            if (!e[a])
                e[a] = find(b);
            else
                bing(b, e[a]);
            if (!e[b])
                e[b] = find(a);
            else
                bing(a, e[b]);
        }
    }
    for (int i = 1; i <= n; i++)
        vis[find(i)] = 1;
    for (int i = 1; i <= n; i++)
        if (vis[i])
            ans++;
    printf("%d", ans);
    return 0;
}