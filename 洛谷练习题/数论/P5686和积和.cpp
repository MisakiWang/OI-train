#include <bits/stdc++.h>
using namespace std;
const int mod = 1e9 + 7;
unsigned long long a[500001], b[500001], prea[500001], preb[500001], ans, suma[500001], sumb[500001];
int main()
{
    int n;
    cin >> n;
    for (int i = 1; i <= n; i++)
        cin >> a[i], prea[i] = (prea[i - 1] + a[i]) % mod;
    for (int i = 1; i <= n; i++)
        cin >> b[i], preb[i] = (preb[i - 1] + b[i]) % mod;
    for (int i = 1; i <= n; i++)
    {
        ans = (ans + (((n + 1) * prea[i] % mod) * preb[i])) % mod;
        suma[i] = (prea[i] + suma[i - 1]) % mod;
        sumb[i] = (preb[i] + sumb[i - 1]) % mod;
    }
    cout << (ans - ((suma[n] * sumb[n]) % mod) + mod) % mod;
    return 0;
}