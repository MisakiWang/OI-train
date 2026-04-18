#include <bits/stdc++.h>
using namespace std;

int f[1000001], n, ans, a;

int find(int x) { return f[x] == x ? x : f[x] = find(f[x]); }

int main()
{
    scanf("%d", &n);
    for (int i = 1; i <= n; i++)
        f[i] = i;
    for (int i = 1; i <= n; i++)
    {
        scanf("%d", &a);
        f[find(i)] = find(a);
    }
    for (int i = 1; i <= n; i++)
        if (f[i] == i)
            ans++;
    printf("%d", ans);
    return 0;
}