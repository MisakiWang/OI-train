#include <bits/stdc++.h>
#define int long long
using namespace std;

const int N = 501;
const int p = 1e9 + 7;
int n, k, nxt[N], id, tmp, f[N][N], g[N][N];
char s[N];
bool x[N][N];

void add(int &a, int b)
{
    a = (a + b % p) % p;
}

signed main()
{
    scanf("%lld%lld", &n, &k);
    scanf("%s", s + 1);
    for (int i = 1; i <= n; i++)
    {
        if (s[i] != '?' && s[i] != '*')
            continue;
        x[i][i] = 1;
        for (int j = i + 1; j <= n; j++)
            if (s[j] == '?' || s[j] == '*')
                x[i][j] = 1;
            else
                break;
    }
    for (int i = 2; i <= n; i++)
    {
        int r;
        for (int l = 1; l <= n - i + 1; l++)
        {
            r = l + i - 1;
            f[l][r] = g[l][r] = 0;
            if ((s[l] != '?' && s[l] != '(') || (s[r] != '?' && s[r] != ')'))
                continue;
            if (l + 1 == r)
            {
                add(f[l][r], 1);
                continue;
            }
            if (r - l - 1 <= k && x[l + 1][r - 1])
                add(f[l][r], 1);
            add(f[l][r], f[l + 1][r - 1] + g[l + 1][r - 1]);
            for (int j = l + 1; j <= min(r - 2, l + k); j++)
                if (x[l + 1][j])
                    add(f[l][r], f[j + 1][r - 1] + g[j + 1][r - 1]);
            for (int j = r - 1; j >= max(l + 2, r - k); j--)
                if (x[j][r - 1])
                    add(f[l][r], f[l + 1][j - 1] + g[l + 1][j - 1]);
            id = tmp = 0;
            for (int j = l + 1; j <= r - 2; j++)
            {
                if (id <= j)
                    id = j + 1;
                while ((s[id] == '*' || s[id] == '?') && id < r - 1)
                    id++;
                nxt[j] = min(id, j + k + 1);
            }
            for (int j = l + 2; j <= nxt[l + 1]; j++)
                add(tmp, f[j][r]);
            add(g[l][r], (f[l][l + 1] + g[l][l + 1]) % p * tmp);
            for (int j = l + 2; j <= r - 2; j++)
            {
                add(tmp, p - f[j][r]);
                for (int k = nxt[j - 1] + 1; k <= nxt[j]; k++)
                    add(tmp, f[k][r]);
                add(g[l][r], (f[l][j] + g[l][j]) % p * tmp);
            }
        }
    }
    printf("%lld", (f[1][n] + g[1][n]) % p);
    return 0;
}