#include <bits/stdc++.h>
using namespace std;

int s[2][200001], top, m, mod, t, n, cnt;
char a;

void add(int x)
{
    cnt++;
    while (x > s[1][top] && top > 0)
        top--;
    s[0][++top] = cnt;
    s[1][top] = x;
}

void find(int x)
{
    int l = 1, r = top;
    while (l < r)
    {
        int mid = (l + r) >> 1;
        if (s[0][mid] < x)
            l = mid + 1;
        else
            r = mid;
    }
    t = s[1][r];
    printf("%d\n", t);
}

int main()
{
    scanf("%d%d", &m, &mod);
    while (m--)
    {
        scanf("%s%d", &a, &n);
        if (a == 'A')
            add((t + n) % mod);
        if (a == 'Q')
            find(cnt - n + 1);
    }
    return 0;
}