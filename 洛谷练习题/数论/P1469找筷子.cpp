#include<bits/stdc++.h>
using namespace std;

int x, n, ans;

int main()
{
    scanf("%d", &n);
    for (int i = 1; i <= n; i++)
        scanf("%d", &x), ans ^= x;
    printf("%d", ans);
}