#include <bits/stdc++.h>
using namespace std;

const int N = 2e5 + 5;
int n, t[N], p[N], d[N], ans;
double cnt = 0.0;

int main()
{
    scanf("%d", &n);
    for (int i = 1; i <= n; i++)
        scanf("%d", &t[i]);
    for (int i = 1; i <= n; i++)
        scanf("%d", &p[i]);
    for (int i = 1; i <= n; i++)
    {
        double b = (double)t[i] / (double)p[i];
        char a;
        cin >> a;
        if (b > cnt)
        {
            // cout << b << " " << cnt << endl;
            cnt = b;
            // cout << cnt << endl;
            if (a == 'K')
                ans = 1;
            else
                ans = 2;
        }
    }
    if (ans == 1)
        printf("Crazy Thursday\n");
    if (ans == 2)
        printf("Maimai yyds\n");
    return 0;
}