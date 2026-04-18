#include <bits/stdc++.h>
using namespace std;

int l, r, a[5] = {0, 2, 3, 5, 7}, ans;

int main()
{
    scanf("%d%d", &l, &r);
    for (int i = l; i <= r; i++)
    {
        int cnt = 0;
        for (int j = 1; j <= 4; j++)
            if (i % a[j] == 0)
                cnt++;
        if (cnt == 2)
            ans++;
    }
    printf("%d", ans);
    return 0;
}