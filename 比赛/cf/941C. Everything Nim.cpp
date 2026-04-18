#include <bits/stdc++.h>
using namespace std;

const int N = 2e5 + 5;
int T, n, ans, b[N];

void solve()
{
    vector<int> a;
    int mex = 0, maxx = 0;
    scanf("%d", &n);
    for (int i = 1, x; i <= n; i++)
        scanf("%d", &x), a.push_back(x);
    sort(a.begin(), a.begin() + n);
    maxx = unique(a.begin(), a.begin() + n) - a.begin();
    while (a[mex] == mex + 1 && mex < maxx)
        mex++;
    if (mex == maxx)
    {
        if (maxx % 2)
            printf("Alice\n");
        else
            printf("Bob\n");
    }
    else
    {
        if (mex % 2 == 0)
            printf("Alice\n");
        else
            printf("Bob\n");
    }
}

int main()
{
    scanf("%d", &T);
    while (T--)
    {
        solve();
    }
    return 0;
}