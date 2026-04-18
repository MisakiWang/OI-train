#include <bits/stdc++.h>
using namespace std;

const int N = 2e5 + 5;
int n, m, r[N], c[N], cnt[3], sta = 1, d[N];
vector<int> e[N];
stack<int> s;

void dfs(int x)
{
    for (int i = d[x]; i < e[x].size(); i = d[x])
    {
        d[x] = i + 1;
        dfs(e[x][i]);
    }
    s.push(x);
}

int main()
{
    scanf("%d%d", &n, &m);
    for (int i = 1, u, v; i <= m; i++)
        scanf("%d%d", &u, &v), c[u]++, r[v]++, e[u].push_back(v);
    for (int i = 1; i <= n; i++)
        sort(e[i].begin(), e[i].end());
    bool f = 1;
    for (int i = 1; i <= n; i++)
    {
        if (r[i] != c[i])
            f = 0;
        if (r[i] - c[i] == 1)
            cnt[1]++;
        if (c[i] - r[i] == 1)
            cnt[2]++, sta = i;
    }
    if ((!f) && !(cnt[1] == 1 && cnt[2] == 1))
        return printf("No"), 0;
    dfs(sta);
    while (!s.empty())
        printf("%d ", s.top()), s.pop();
    return 0;
}