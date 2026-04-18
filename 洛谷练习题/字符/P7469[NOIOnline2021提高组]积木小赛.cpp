#include <bits/stdc++.h>
#define int long long
using namespace std;
const int N = 3005, B = 51971;
const int mod = 2005091020050911;
int n, H[N * N];
char a[N], b[N];

signed main()
{
    scanf("%d %s %s", &n, a + 1, b + 1);
    for (int i = 1; i <= n; i++)
    {
        int v = 0, p = 1;
        for (int j = i; j <= n; j++)
        {
            while (p <= n && a[p] != b[j])
                p++;
            if (p > n)
                break;
            p++;
            v = (1LL * v * B + b[j] - 'a' + 1) % mod;
            H[++H[0]] = v;
        }
    }
    sort(H + 1, H + H[0] + 1);
    printf("%d\n", unique(H + 1, H + H[0] + 1) - H - 1);
    return 0;
}