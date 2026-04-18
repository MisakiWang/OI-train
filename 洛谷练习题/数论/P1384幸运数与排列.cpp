#include <cstdio>
#include <string>
#include <iostream>
#include <sstream>
#include <algorithm>

using namespace std;

long long P[2000], sz, Ans, N, K;

long long Q[10000];
int size;

void Dfs(int k, long long s)
{
    Q[++size] = s;
    if (k == 11)
    {
        return;
    }
    Dfs(k + 1, s * 10 + 4);
    Dfs(k + 1, s * 10 + 7);
}

void Init()
{
    Dfs(1, 0);
    sort(Q + 1, Q + size + 1);
}

long long Fac(long long s)
{
    if (s == 1)
        return 1;
    return s * Fac(s - 1);
}

bool Check(long long n)
{
    stringstream ss;
    string s;
    ss << n;
    ss >> s;
    bool f = 1;
    for (int i = 0; i < s.size(); i++)
        if (s[i] != '4' && s[i] != '7')
        {
            f = 0;
            break;
        }
    return f;
}

int main()
{
    scanf("%lld%lld", &N, &K);
    K--;
    long long last = 1;
    Init();
    for (int i = 1; i <= size; i++)
        if (Q[i] < max(1ll, N - 13) && Check(Q[i]))
            Ans++;
    for (int i = max(1ll, N - 13); i < N; i++)
    {
        long long tmp = Fac(N - i);
        long long l = 0, r = N - i, mid, ans = 0;
        while (l <= r)
        {
            mid = (l + r) >> 1;
            if (mid * tmp > K)
                r = mid - 1;
            else
                ans = mid, l = mid + 1;
        }
        K -= ans * tmp;
        last += ans;
        ans++;
        for (int j = 1; j <= sz; j++)
            if (P[j] <= ans)
                ans++;
        P[++sz] = ans;
        sort(P + 1, P + sz + 1);
        if (Check(i) && Check(max(0ll, N - 14) + ans))
            Ans++;
    }
    long long ans = 1;
    for (int j = 1; j <= sz; j++)
        if (P[j] <= ans)
            ans++;
    if (Check(N) && Check(max(0ll, N - 14) + ans))
        Ans++;
    if (K > 0)
        puts("-1");
    else
        printf("%lld\n", Ans);
}