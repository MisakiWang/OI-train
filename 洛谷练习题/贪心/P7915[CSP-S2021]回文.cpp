#include <bits/stdc++.h>
using namespace std;

const int N = 1e6 + 5;
int T, n, a[N], p[5], cnt;
bool vis[N];
char ans[N];

int main()
{
    scanf("%d", &T);
    while (T--)
    {
        scanf("%d", &n);
        n <<= 1;
        for (int i = 1; i <= n; i++)
        {
            scanf("%d", &a[i]);
            if (a[1] == a[i])
                p[1] = i;
            vis[i] = 0;
        }
        for (int i = n; i >= 1; i--)
        {
            if (a[n] == a[i])
                p[2] = i;
        }
        int l = 1, r = n, tl = p[1] - 1, tr = p[1] + 1, totl = 1, totr = n;
        ans[1] = ans[n] = 'L';
        vis[l] = vis[p[1]] = 1;
        l++;
        while (totl != totr - 1)
        {
            if (a[tl] == a[l] && !vis[tl] && !vis[l] && l != tl)
            {
                ans[++totl] = 'L', ans[--totr] = 'L';
                vis[tl] = vis[l] = 1;
                tl--, l++;
                continue;
            }
            if (a[l] == a[tr] && !vis[l] && !vis[tr] && l != tr)
            {
                ans[++totl] = 'L', ans[--totr] = 'R';
                vis[l] = vis[tr] = 1;
                l++, tr++;
                continue;
            }
            if (a[r] == a[tl] && !vis[tl] && !vis[r] && r != tl)
            {
                ans[++totl] = 'R', ans[--totr] = 'L';
                vis[r] = vis[tl] = 1;
                r--, tl--;
                continue;
            }
            if (a[r] == a[tr] && !vis[tr] && !vis[r] && r != tr)
            {
                ans[++totl] = 'R', ans[--totr] = 'R';
                vis[r] = vis[tr] = 1;
                r--, tr++;
                continue;
            }
            break;
        }
        if (totl == totr - 1)
        {
            for (int i = 1; i <= n; i++)
                printf("%c", ans[i]);
            printf("\n");
            continue;
        }
        for (int i = 1; i <= n; i++)
            vis[i] = 0;
        l = 1, r = n, tl = p[2] - 1, tr = p[2] + 1, totl = 1, totr = n;
        ans[1] = 'R', ans[n] = 'L';
        vis[r] = vis[p[2]] = 1;
        r--;
        while (totl != totr - 1)
        {
            if (a[tl] == a[l] && !vis[tl] && !vis[l] && l != tl)
            {
                ans[++totl] = 'L', ans[--totr] = 'L';
                vis[tl] = vis[l] = 1;
                tl--, l++;
                continue;
            }
            if (a[l] == a[tr] && !vis[l] && !vis[tr] && l != tr)
            {
                ans[++totl] = 'L', ans[--totr] = 'R';
                vis[l] = vis[tr] = 1;
                l++, tr++;
                continue;
            }
            if (a[r] == a[tl] && !vis[tl] && !vis[r] && r != tl)
            {
                ans[++totl] = 'R', ans[--totr] = 'L';
                vis[r] = vis[tl] = 1;
                r--, tl--;
                continue;
            }
            if (a[r] == a[tr] && !vis[tr] && !vis[r] && r != tr)
            {
                ans[++totl] = 'R', ans[--totr] = 'R';
                vis[r] = vis[tr] = 1;
                r--, tr++;
                continue;
            }
            break;
        }
        if (totl == totr - 1)
        {
            for (int i = 1; i <= n; i++)
                printf("%c", ans[i]);
            printf("\n");
            continue;
        }
        printf("-1\n");
    }
    return 0;
}