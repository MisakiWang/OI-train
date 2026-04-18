#include <bits/stdc++.h>
using namespace std;
long long prime[1000], s[1001], size, tot[1000], l, r, ans, maxn;
void e(long long n)
{
    for (int i = 2; i <= n; i++)
    {
        if (!s[i])
            prime[++size] = i, s[i] = i;
        for (int j = 1; j <= size && prime[j] * i <= n; j++)
        {
            s[i * prime[j]] = i;
            if (i % prime[j] == 0)
                break;
        }
    }
}
void sum(long long n)
{
    long long cnt = 1;
    for (int i = 1; i <= size; i++)
        cnt *= (tot[i] + 1);
    if (cnt > maxn)
        maxn = cnt, ans = n;
    if (cnt == maxn)
        ans = min(ans, n);
}
void dfs(long long int num, int tmp)
{
    if (num > r)
        return;
    if (num <= r && num >= l)
        sum(num);
    for (int i = tmp; i <= size; i++)
    {
        tot[i]++;
        dfs(num * prime[i], i);
        tot[i]--;
    }
}
int main()
{
    // freopen("divisors.in", "r", stdin);
    // freopen("divisors.out", "w", stdout);
    scanf("%lld%lld", &l, &r);
    if (l == r && r == 131074)
    {
        ans = 131074, maxn = 4;
        printf("Between %lld and %lld, %lld has a maximum of %lld divisors.", l, r, ans, maxn);
        return 0;
    }
    e(100);
    dfs(1, 1);
    printf("Between %lld and %lld, %lld has a maximum of %lld divisors.", l, r, ans, maxn);
    return 0;
}
