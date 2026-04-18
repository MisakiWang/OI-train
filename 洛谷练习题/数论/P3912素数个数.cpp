#include <bits/stdc++.h>
using namespace std;

const int N = 1e8 + 8;
int prime[10000001], tot, n;
bool num[N];

int main()
{
    scanf("%d", &n);
    for (int i = 2; i <= n; i++)
    {
        if (!num[i])
            prime[++tot] = i, num[i] = 1;
        for (int j = 1; j <= tot && prime[j] * i <= n; j++)
            num[prime[j] * i] = 1;
    }
    printf("%d", tot);
    return 0;
}