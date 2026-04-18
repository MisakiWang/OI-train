#include <bits/stdc++.h>
using namespace std;
const int n = 1e6 + 1;
long long l, r;
int prime[n], num, ans;
bool vis[n], v[n];
void e()
{
    for (int i = 2; i <= 50000; i++)
    {
        if (!v[i])
            prime[++num] = i;
        for (int j = 1; prime[j] * i <= 50000; j++)
        {
            v[i * prime[j]] = 1;
            if (i % prime[j] == 0)
                break;
        }
    }
}
int main()
{
    cin >> l >> r;
    if (l == 1)
        l = 2;
    e();
    for (int i = 1; i <= num; i++)
    {
        long long p = prime[i], s = (l + p - 1) / p * p > 2 * p ? (l + p - 1) / p * p : 2 * p;
        for (long long j = s; j <= r; j += p)
        {
            vis[j - l + 1] = 1;
        }
    }
    for (int i = 1; i <= r - l + 1; i++)
        if (!vis[i])
            ans++;
    cout << ans;
    return 0;
}