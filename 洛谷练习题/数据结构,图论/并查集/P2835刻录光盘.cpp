#include <bits/stdc++.h>
using namespace std;

int f[201], n, a, ans, in[201];

int find(int x) { return f[x] == x ? f[x] : f[x] = find(f[x]); }

int main()
{
    scanf("%d", &n);
    for (int i = 1; i <= n; i++)
        f[i] = i;
    for (int i = 1; i <= n; i++)
        while (scanf("%d", &a) && a)
        {
            in[a]++;
            f[find(a)] = find(i);
        }
    for (int i = 1; i <= n; i++)
        if (f[i] == i || !in[i])
            ans++;
    printf("%d", ans);
    return 0;
}