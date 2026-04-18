#include <bits/stdc++.h>
using namespace std;

int n, m, head[30], num, s = -1, sum, r[30], ru[30], c[30], dis[30], t;
vector<int> ans;
bool used[30];
string a;
struct edge
{
    int v, nxt;
} e[1001];

void add(int u, int v)
{
    e[++num].nxt = head[u];
    e[num].v = v;
    head[u] = num;
}

bool tp()
{
    queue<int> q;
    memset(dis, 0, sizeof(dis));
    ans.clear();
    for (int i = 0; i <= 26; i++)
        ru[i] = r[i];
    for (int i = 0; i <= 26; i++)
        if (!ru[i] && used[i])
            q.push(i), dis[i] = 1;
    while (!q.empty())
    {
        int u = q.front();
        t = u;
        ans.push_back(u);
        q.pop();
        for (int i = head[u]; i; i = e[i].nxt)
        {
            int v = e[i].v;
            dis[v] = max(dis[v], dis[u] + 1);
            ru[v]--;
            if (!ru[v])
                q.push(v);
        }
    }
    for (int i = 0; i <= 26; i++)
        if (ru[i])
            return true;
    return false;
}

int main()
{
    scanf("%d%d", &n, &m);
    for (int i = 1; i <= m; i++)
    {
        cin >> a;
        int u = a[0] - 'A', v = a[2] - 'A';
        if (!used[u])
            sum++;
        if (!used[v])
            sum++;
        used[u] = used[v] = 1;
        if (i == 1 || s == v)
            s = u;
        add(u, v);
        r[v]++, c[u]++;
        if (tp())
            return printf("Inconsistency found after %d relations.", i), 0;
        else if (sum >= n && dis[t] == n)
        {
            printf("Sorted sequence determined after %d relations: ", i);
            for (int i = 0; i < ans.size(); i++)
                printf("%c", ans[i] + 'A');
            cout << ".";
            return 0;
        }
    }
    if (sum < n)
        printf("Sorted sequence cannot be determined.");
    return 0;
}