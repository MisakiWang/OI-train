#include <bits/stdc++.h>
using namespace std;

const int N = 3e6 + 6;
int n, top, ans[N];
struct Stack
{
    int id, w;
} s[N];

int main()
{
    scanf("%d", &n);
    for (int i = 1, x; i <= n; i++)
    {
        scanf("%d", &x);
        while (top && s[top].w < x)
            ans[s[top].id] = i, top--;
        s[++top].w = x, s[top].id = i;
    }
    for (int i = 1; i <= n; i++)
        printf("%d ", ans[i]);
    return 0;
}