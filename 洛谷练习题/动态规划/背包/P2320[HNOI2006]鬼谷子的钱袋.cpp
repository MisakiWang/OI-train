#include <bits/stdc++.h>
using namespace std;

int n, ans[10000001], num;

int main()
{
    scanf("%d", &n);
    for (int i = n; i > 0; i >>= 1)
        ans[++num] = (i >> 1) + (i & 1);
    printf("%d\n", num);
    for (int i = num; i >= 1; i--)
        printf("%d ", ans[i]);
    return 0;
}