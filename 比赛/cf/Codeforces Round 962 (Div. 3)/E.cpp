#include <bits/stdc++.h>
#define int long long
using namespace std;

const int p = 1e9 + 7;
const int N = 2e5 + 5;
int T, a[N], b[3 * N], c[2] = {-1, 1};
string s;

void solve()
{
    cin >> s;
    int l = s.length(), ans = 0;
    memset(a, 0, sizeof(a));
    memset(b, 0, sizeof(b));
    for (int i = 0; i < l; i++)
        a[i + 1] = a[i] + c[s[i] - '0'];
    for (int i = 1; i <= l; i++)
    {
        b[a[i - 1] + l] += i;
        ans = (ans + ((b[a[i] + l] % p) * ((l - i + 1) % p)) % p) % p;
    }
    printf("%lld\n", (ans % p + p) % p);
}

signed main()
{
    scanf("%lld", &T);
    while (T--)
        solve();
}